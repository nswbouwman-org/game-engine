#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <string>
#include <utility>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <engine/components/Component.h>
#include <engine/components/LevelTrigger.h>
#include <engine/level/LevelLoader.h>
#include <engine/level/SpawnPoint.h>
#include <engine/world/Camera.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>
#include <engine/world/SceneManager.h>

#include "facades/IRenderFacade.h"
#include "mocks/MockRenderFacade.h"
#include "mocks/SceneManagerTestAccess.h"
#include "mocks/ServiceLocatorGuard.h"

using engine::SceneManagerTestAccess;

namespace
{

	// How often the engine called a level or a component. Lives outside them,
	// so a test can still read it after they have been cleaned up.
	struct Calls
	{
			int loads = 0;
			int unloads = 0;
			int starts = 0;
			int updates = 0;
			int destroys = 0;
	};

	// A component that counts how often the engine calls it.
	class CountingComponent : public engine::Component
	{
		public:
			explicit CountingComponent(Calls& calls)
				: m_calls(calls)
			{
			}

			void OnStart() override { ++m_calls.starts; }

			void OnUpdate(float /*deltaTime*/) override { ++m_calls.updates; }

			void OnDestroy() override { ++m_calls.destroys; }

		private:
			Calls& m_calls;
	};

	// A level with two objects, named after the level, so a test can see which level they came from.
	class TestLevel : public engine::Scene
	{
		public:
			TestLevel(Calls& calls, std::string objectPrefix)
				: m_calls(calls)
				, m_objectPrefix(std::move(objectPrefix))
			{
			}

			void OnLoad() override
			{
				++m_calls.loads;
				CreateGameObject(m_objectPrefix + "A")->AddComponent<CountingComponent>(m_calls);
				CreateGameObject(m_objectPrefix + "B")->AddComponent<CountingComponent>(m_calls);
			}

			void OnUnload() override { ++m_calls.unloads; }

		private:
			Calls& m_calls;
			std::string m_objectPrefix;
	};

	// A level with a player at (0, 0) and a goal at (200, 0), 64 by 64 pixels.
	class GoalLevel : public engine::Scene
	{
		public:
			std::string nextLevel;
			std::function<void()> onReached;

			void OnLoad() override
			{
				engine::GameObject* player = CreateGameObject("Player");
				player->tag = "Player";
				player->persistent = true;

				engine::GameObject* goal = CreateGameObject("Goal");
				goal->GetTransform().position = { 200.0f, 0.0f };
				auto* trigger = goal->AddComponent<engine::LevelTrigger>();
				trigger->nextLevel = nextLevel;
				trigger->onReached = onReached;
			}
	};

	// A level that describes itself like LevelLoader does (US01): a name, a background and a spawn point.
	// A carried player is put at that spawn point, the same way LevelLoader does it for a level file.
	class SpawnLevel : public engine::Scene
	{
		public:
			SpawnLevel(std::string levelName, engine::Point playerSpawn, bool describesItself = true)
				: m_levelName(std::move(levelName))
				, m_playerSpawn(playerSpawn)
				, m_describesItself(describesItself)
			{
			}

			void OnLoad() override
			{
				if (m_describesItself)
				{
					SetLevelName(m_levelName);
					SetBackground({ 0.1f, 0.2f, 0.3f, 1.0f });
					AddSpawnPoint({ "player", m_playerSpawn });
				}

				engine::GameObject* player = FindByTag("Player");
				if (player == nullptr)
				{
					player = CreateGameObject("Player");
					player->tag = "Player";
					player->persistent = true;
				}

				const engine::SpawnPoint* spawn = FindSpawnPoint("player");
				if (spawn != nullptr)
					player->GetTransform().position = spawn->position;
			}

		private:
			std::string m_levelName;
			engine::Point m_playerSpawn;
			bool m_describesItself;
	};

	// A level that is built from a level file (US01), with a persistent player (US07).
	// The player is created before the file is loaded, so LevelLoader puts it at the spawn point "player".
	class FileLevel : public engine::Scene
	{
		public:
			explicit FileLevel(std::string path)
				: m_path(std::move(path))
			{
			}

			void OnLoad() override
			{
				if (FindByTag("Player") == nullptr)
				{
					engine::GameObject* player = CreateGameObject("Player");
					player->tag = "Player";
					player->persistent = true;
				}
				REQUIRE(engine::LevelLoader::Load(*this, m_path));
			}

		private:
			std::string m_path;
	};

	void WriteLevelFile(const std::filesystem::path& path, const std::string& contents)
	{
		std::ofstream stream(path, std::ios::binary);
		stream << contents;
	}

	// A level with a persistent hero, a normal object, a hat on the hero and a camera on the hero.
	class HeroLevel : public engine::Scene
	{
		public:
			explicit HeroLevel(Calls& heroCalls)
				: m_heroCalls(heroCalls)
			{
			}

			void OnLoad() override
			{
				engine::GameObject* hero = CreateGameObject("Hero");
				hero->persistent = true;
				hero->AddComponent<CountingComponent>(m_heroCalls);

				engine::GameObject* hat = CreateGameObject("Hat");
				hat->SetParent(hero);

				auto* camera = CreateGameObject<engine::Camera>("Camera");
				camera->SetParent(hero);
				SetMainCamera(camera);

				CreateGameObject("Rock");
			}

		private:
			Calls& m_heroCalls;
	};

	// Two levels, so a test can go from "First" to "Second". The loading screen does not wait.
	void RegisterTwoLevels(engine::SceneManager& scenes, Calls& first, Calls& second)
	{
		scenes.RegisterLevel("First", [&first] { return std::make_unique<TestLevel>(first, "First"); });
		scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
		scenes.SetLoadingScreenDuration(0.0f);
	}

} // namespace

//////////////////////////////////////////////////////////////////////////
// Minimum: at least two levels, LoadLevel, ReloadLevel and UnloadLevel, and clean up
//////////////////////////////////////////////////////////////////////////

// UT07.1
TEST_CASE("two levels can be registered and the first loads at once", "[US07][Minimum]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);
	REQUIRE(scenes.GetLevelCount() == 2);

	REQUIRE(scenes.LoadLevel("First"));

	REQUIRE(scenes.GetActiveScene() != nullptr);
	REQUIRE(scenes.GetCurrentLevelName() == "First");
	REQUIRE(scenes.GetActiveScene()->GetObjectCount() == 2);
	REQUIRE(first.loads == 1);
	REQUIRE_FALSE(scenes.IsLoadingScreenVisible());
}

// UT07.2
TEST_CASE("an unknown level gives an error and the current level stays", "[US07][Minimum]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);
	REQUIRE(scenes.LoadLevel("First"));

	REQUIRE_FALSE(scenes.LoadLevel("Missing"));
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetCurrentLevelName() == "First");
	REQUIRE(first.loads == 1);
	REQUIRE(first.destroys == 0);
	REQUIRE_FALSE(scenes.IsLoadingScreenVisible());
}

// UT07.3
TEST_CASE("LoadLevel switches at the end of the frame", "[US07][Minimum]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);
	REQUIRE(scenes.LoadLevel("First"));

	REQUIRE(scenes.LoadLevel("Second"));

	// Asked for, but not done in the middle of a frame.
	REQUIRE(scenes.GetCurrentLevelName() == "First");
	REQUIRE(second.loads == 0);

	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetCurrentLevelName() == "Second");
	REQUIRE(second.loads == 1);
	REQUIRE(scenes.GetActiveScene()->GetName() == "Second");
}

// UT07.4
TEST_CASE("after a level switch all objects of the old level are cleaned up", "[US07][Minimum]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);
	REQUIRE(scenes.LoadLevel("First"));
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(first.destroys == 0);

	REQUIRE(scenes.LoadLevel("Second"));
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(first.unloads == 1);
	REQUIRE(first.destroys == 2);
	REQUIRE(scenes.GetActiveScene()->FindByName("FirstA") == nullptr);
	REQUIRE(scenes.GetActiveScene()->FindByName("FirstB") == nullptr);
	REQUIRE(scenes.GetActiveScene()->GetObjectCount() == 2);
}

// UT07.5
TEST_CASE("ReloadLevel replaces the objects of the current level by new ones", "[US07][Minimum]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);
	REQUIRE(scenes.LoadLevel("First"));
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.ReloadLevel());
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetCurrentLevelName() == "First");
	REQUIRE(first.loads == 2);
	REQUIRE(first.unloads == 1);
	REQUIRE(first.destroys == 2);

	// The old objects are gone, they do not pile up.
	REQUIRE(scenes.GetActiveScene()->GetObjectCount() == 2);
}

// UT07.6
TEST_CASE("ReloadLevel without a loaded level does nothing", "[US07][Minimum]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);

	REQUIRE_FALSE(scenes.ReloadLevel());

	// A scene that is not a level cannot be reloaded as a level either.
	scenes.RegisterScene("Menu", [&first] { return std::make_unique<TestLevel>(first, "Menu"); });
	REQUIRE(scenes.LoadScene("Menu"));
	REQUIRE_FALSE(scenes.ReloadLevel());
	REQUIRE(scenes.GetCurrentLevelName().empty());
}

// UT07.7
TEST_CASE("UnloadLevel removes the level and all its objects at the end of the frame", "[US07][Minimum]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);
	REQUIRE(scenes.LoadLevel("First"));
	SceneManagerTestAccess::RunFrame(scenes);

	scenes.UnloadLevel();

	// During the frame the level is still there.
	REQUIRE(scenes.GetActiveScene() != nullptr);
	REQUIRE(first.destroys == 0);

	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetActiveScene() == nullptr);
	REQUIRE(scenes.GetCurrentLevelName().empty());
	REQUIRE(first.unloads == 1);
	REQUIRE(first.destroys == 2);

	// A second unload, and a frame without a scene, do not crash.
	scenes.UnloadLevel();
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(scenes.GetActiveScene() == nullptr);
}

//////////////////////////////////////////////////////////////////////////
// Medium: next level through a trigger
//////////////////////////////////////////////////////////////////////////

// UT07.8
TEST_CASE("LoadNextLevel follows the order of registration and stops at the last level", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);
	REQUIRE(scenes.LoadLevel("First"));
	REQUIRE(scenes.HasNextLevel());

	REQUIRE(scenes.LoadNextLevel());
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(scenes.GetCurrentLevelName() == "Second");

	REQUIRE_FALSE(scenes.HasNextLevel());
	REQUIRE_FALSE(scenes.LoadNextLevel());
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(scenes.GetCurrentLevelName() == "Second");
	REQUIRE(second.loads == 1);
}

// UT07.9
TEST_CASE("the next level starts when the player reaches the goal", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls second;
	scenes.RegisterLevel("Goal", [] { return std::make_unique<GoalLevel>(); });
	scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Goal"));
	engine::GameObject* player = scenes.GetActiveScene()->FindByName("Player");

	// Far away from the goal: nothing happens.
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(scenes.GetCurrentLevelName() == "Goal");

	player->GetTransform().position = { 200.0f, 0.0f };
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetCurrentLevelName() == "Second");
	REQUIRE(second.loads == 1);
}

// UT07.10
TEST_CASE("the goal only reacts inside its area", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls second;
	scenes.RegisterLevel("Goal", [] { return std::make_unique<GoalLevel>(); });
	scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Goal"));
	engine::GameObject* player = scenes.GetActiveScene()->FindByName("Player");

	// The area is 64 wide around x = 200, so 232 is the last pixel inside.
	player->GetTransform().position = { 233.0f, 0.0f };
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(scenes.GetCurrentLevelName() == "Goal");

	player->GetTransform().position = { 200.0f, 33.0f };
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(scenes.GetCurrentLevelName() == "Goal");

	player->GetTransform().position = { 232.0f, 32.0f };
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(scenes.GetCurrentLevelName() == "Second");
}

// UT07.11
TEST_CASE("an object without the target tag does not trigger the goal", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls second;
	scenes.RegisterLevel("Goal", [] { return std::make_unique<GoalLevel>(); });
	scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Goal"));

	// A rock in the goal does not count, only the player does.
	engine::GameObject* rock = scenes.GetActiveScene()->CreateGameObject("Rock");
	rock->tag = "Rock";
	rock->GetTransform().position = { 200.0f, 0.0f };
	SceneManagerTestAccess::RunFrame(scenes);
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetCurrentLevelName() == "Goal");
}

// UT07.12
TEST_CASE("a goal can name the level that follows", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls second;
	Calls third;
	scenes.RegisterLevel("Goal",
		[]
		{
			auto level = std::make_unique<GoalLevel>();
			level->nextLevel = "Third";
			return level;
		});
	scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
	scenes.RegisterLevel("Third", [&third] { return std::make_unique<TestLevel>(third, "Third"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Goal"));
	scenes.GetActiveScene()->FindByName("Player")->GetTransform().position = { 200.0f, 0.0f };

	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetCurrentLevelName() == "Third");
	REQUIRE(second.loads == 0);
}

// UT07.13
TEST_CASE("onReached replaces loading a level and runs only once", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls second;
	int reached = 0;
	scenes.RegisterLevel("Goal",
		[&reached]
		{
			auto level = std::make_unique<GoalLevel>();
			level->onReached = [&reached]
			{
				++reached;
			};
			return level;
		});
	scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Goal"));
	scenes.GetActiveScene()->FindByName("Player")->GetTransform().position = { 200.0f, 0.0f };

	SceneManagerTestAccess::RunFrame(scenes);
	SceneManagerTestAccess::RunFrame(scenes);
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(reached == 1);
	REQUIRE(scenes.GetCurrentLevelName() == "Goal");
	REQUIRE(second.loads == 0);
}

// UT07.14
TEST_CASE("the goal of the last level does not load anything", "[US07][Medium]")
{
	engine::SceneManager scenes;
	scenes.RegisterLevel("Goal", [] { return std::make_unique<GoalLevel>(); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Goal"));
	scenes.GetActiveScene()->FindByName("Player")->GetTransform().position = { 200.0f, 0.0f };

	SceneManagerTestAccess::RunFrame(scenes);
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetCurrentLevelName() == "Goal");
	REQUIRE_FALSE(scenes.IsLoadingScreenVisible());
}

//////////////////////////////////////////////////////////////////////////
// Medium: persistent objects, such as the player, stay when the level changes
//////////////////////////////////////////////////////////////////////////

// UT07.15
TEST_CASE("a persistent object stays alive when the next level starts", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls heroCalls;
	Calls second;
	scenes.RegisterLevel("Hero", [&heroCalls] { return std::make_unique<HeroLevel>(heroCalls); });
	scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Hero"));
	SceneManagerTestAccess::RunFrame(scenes);
	engine::GameObject* hero = scenes.GetActiveScene()->FindByName("Hero");
	hero->GetTransform().position = { 42.0f, 7.0f };

	REQUIRE(scenes.LoadLevel("Second"));
	SceneManagerTestAccess::RunFrame(scenes);

	engine::Scene* scene = scenes.GetActiveScene();
	REQUIRE(scene->GetName() == "Second");

	// The same object, not a copy, now in the new scene and with its state intact.
	REQUIRE(scene->FindByName("Hero") == hero);
	REQUIRE(hero->GetScene() == scene);
	REQUIRE(hero->GetTransform().position.x == Catch::Approx(42.0f));
	REQUIRE(hero->GetTransform().position.y == Catch::Approx(7.0f));
	REQUIRE(heroCalls.destroys == 0);

	// Normal objects of the old level are gone: the hero came along, the rock did not.
	REQUIRE(scene->FindByName("Rock") == nullptr);
	REQUIRE(scene->FindByName("SecondA") != nullptr);
}

// UT07.16
TEST_CASE("a persistent object keeps running in the next level without starting again", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls heroCalls;
	Calls second;
	scenes.RegisterLevel("Hero", [&heroCalls] { return std::make_unique<HeroLevel>(heroCalls); });
	scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Hero"));
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(heroCalls.starts == 1);
	REQUIRE(heroCalls.updates == 1);

	REQUIRE(scenes.LoadLevel("Second"));
	SceneManagerTestAccess::RunFrame(scenes); // the switch itself
	SceneManagerTestAccess::RunFrame(scenes); // the first frame of the new level

	REQUIRE(heroCalls.starts == 1);
	REQUIRE(heroCalls.updates == 2);
}

// UT07.17
TEST_CASE("the children of a persistent object stay with it", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls heroCalls;
	Calls second;
	scenes.RegisterLevel("Hero", [&heroCalls] { return std::make_unique<HeroLevel>(heroCalls); });
	scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Hero"));

	REQUIRE(scenes.LoadLevel("Second"));
	SceneManagerTestAccess::RunFrame(scenes);

	engine::Scene* scene = scenes.GetActiveScene();
	engine::GameObject* hero = scene->FindByName("Hero");
	engine::GameObject* hat = scene->FindByName("Hat");
	REQUIRE(hat != nullptr);
	REQUIRE(hat->GetParent() == hero);
	REQUIRE(hat->GetScene() == scene);

	// Hero, hat and camera from the old level, and the two objects of the new one.
	REQUIRE(scene->GetObjectCount() == 5);
}

// UT07.18
TEST_CASE("the camera of the player goes with the player", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls heroCalls;
	Calls second;
	scenes.RegisterLevel("Hero", [&heroCalls] { return std::make_unique<HeroLevel>(heroCalls); });
	scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Hero"));
	engine::Camera* camera = scenes.GetActiveScene()->GetMainCamera();
	REQUIRE(camera != nullptr);

	REQUIRE(scenes.LoadLevel("Second"));
	SceneManagerTestAccess::RunFrame(scenes);

	// The new level did not set a camera, so the camera of the hero is still the main camera.
	REQUIRE(scenes.GetActiveScene()->GetMainCamera() == camera);
}

// UT07.19
TEST_CASE("a persistent object below a normal parent leaves it and keeps its place in the world", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls second;
	scenes.RegisterLevel("Platform",
		[]
		{
			class PlatformLevel : public engine::Scene
			{
				public:
					void OnLoad() override
					{
						engine::GameObject* platform = CreateGameObject("Platform");
						platform->GetTransform().position = { 100.0f, 50.0f };

						engine::GameObject* passenger = CreateGameObject("Passenger");
						passenger->GetTransform().position = { 10.0f, 5.0f };
						passenger->persistent = true;
						passenger->SetParent(platform);
					}
			};
			return std::make_unique<PlatformLevel>();
		});
	scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Platform"));

	REQUIRE(scenes.LoadLevel("Second"));
	SceneManagerTestAccess::RunFrame(scenes);

	engine::Scene* scene = scenes.GetActiveScene();
	engine::GameObject* passenger = scene->FindByName("Passenger");
	REQUIRE(passenger != nullptr);
	REQUIRE(scene->FindByName("Platform") == nullptr);
	REQUIRE(passenger->GetParent() == nullptr);
	REQUIRE(passenger->GetWorldPosition().x == Catch::Approx(110.0f));
	REQUIRE(passenger->GetWorldPosition().y == Catch::Approx(55.0f));
}

// UT07.20
TEST_CASE("a persistent object that was destroyed does not come along", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls heroCalls;
	Calls second;
	scenes.RegisterLevel("Hero", [&heroCalls] { return std::make_unique<HeroLevel>(heroCalls); });
	scenes.RegisterLevel("Second", [&second] { return std::make_unique<TestLevel>(second, "Second"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Hero"));
	scenes.GetActiveScene()->Destroy(scenes.GetActiveScene()->FindByName("Hero"));

	REQUIRE(scenes.LoadLevel("Second"));
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(heroCalls.destroys == 1);
	REQUIRE(scenes.GetActiveScene()->FindByName("Hero") == nullptr);
	REQUIRE(scenes.GetActiveScene()->FindByName("Hat") == nullptr);
	REQUIRE(scenes.GetActiveScene()->GetObjectCount() == 2);
}

// UT07.21
TEST_CASE("a plain scene such as the menu does not keep persistent objects", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls heroCalls;
	Calls menu;
	scenes.RegisterLevel("Hero", [&heroCalls] { return std::make_unique<HeroLevel>(heroCalls); });
	scenes.RegisterScene("Menu", [&menu] { return std::make_unique<TestLevel>(menu, "Menu"); });
	scenes.SetLoadingScreenDuration(0.0f);
	REQUIRE(scenes.LoadLevel("Hero"));

	REQUIRE(scenes.LoadScene("Menu"));
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(heroCalls.destroys == 1);
	REQUIRE(scenes.GetActiveScene()->FindByName("Hero") == nullptr);
	REQUIRE(scenes.GetCurrentLevelName().empty());
}

// UT07.22
TEST_CASE("a level can be started from a plain scene such as the menu", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	Calls menu;
	RegisterTwoLevels(scenes, first, second);
	scenes.RegisterScene("Menu", [&menu] { return std::make_unique<TestLevel>(menu, "Menu"); });
	REQUIRE(scenes.LoadScene("Menu"));

	REQUIRE(scenes.LoadLevel("First"));
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetCurrentLevelName() == "First");
	REQUIRE(menu.destroys == 2);
	REQUIRE(first.loads == 1);
}

//////////////////////////////////////////////////////////////////////////
// Medium: loading screen
//////////////////////////////////////////////////////////////////////////

// UT07.23
TEST_CASE("a loading screen is visible while a level loads", "[US07][Medium]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);
	scenes.SetLoadingScreenDuration(0.3f);
	REQUIRE(scenes.LoadLevel("First"));
	SceneManagerTestAccess::RunFrame(scenes);

	// Normal play: the test levels draw nothing, so there is no loading screen.
	REQUIRE(renderer.rects.empty());
	REQUIRE(renderer.texts.empty());

	REQUIRE(scenes.LoadLevel("Second"));
	REQUIRE(scenes.IsLoadingScreenVisible());
	SceneManagerTestAccess::RunFrame(scenes, 0.1f);

	REQUIRE_FALSE(renderer.rects.empty());
	REQUIRE(renderer.texts.empty());
	// "Loading Second" is the white pixel font: 13 letters, and the space is not a glyph.
	REQUIRE(renderer.sprites.size() == 13);
	REQUIRE(renderer.sprites[0].find("font_white") != std::string::npos);
}

// UT07.24
TEST_CASE("the loading screen stays for the set time and the old level stands still", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);
	scenes.SetLoadingScreenDuration(0.35f);
	REQUIRE(scenes.LoadLevel("First"));
	SceneManagerTestAccess::RunFrame(scenes);
	const int updatesBeforeLoading = first.updates;

	REQUIRE(scenes.LoadLevel("Second"));

	// 0.1 + 0.1 + 0.1 = 0.3 seconds: still the loading screen, still the old level, but it does not run.
	for (int frame = 0; frame < 3; ++frame)
	{
		SceneManagerTestAccess::RunFrame(scenes, 0.1f);
		REQUIRE(scenes.IsLoadingScreenVisible());
		REQUIRE(scenes.GetCurrentLevelName() == "First");
	}
	REQUIRE(first.updates == updatesBeforeLoading);

	// 0.4 seconds: long enough.
	SceneManagerTestAccess::RunFrame(scenes, 0.1f);
	REQUIRE_FALSE(scenes.IsLoadingScreenVisible());
	REQUIRE(scenes.GetCurrentLevelName() == "Second");
}

// UT07.25
TEST_CASE("the loading screen is drawn before the old level is removed", "[US07][Minimum]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);
	REQUIRE(scenes.LoadLevel("First"));
	REQUIRE(scenes.LoadLevel("Second"));

	// A frame that ends without a Render in between: the screen was never shown, so nothing changes yet.
	SceneManagerTestAccess::Update(scenes);
	SceneManagerTestAccess::EndFrame(scenes);
	REQUIRE(scenes.GetCurrentLevelName() == "First");

	SceneManagerTestAccess::Render(scenes);
	SceneManagerTestAccess::EndFrame(scenes);
	REQUIRE(scenes.GetCurrentLevelName() == "Second");
	REQUIRE_FALSE(renderer.rects.empty());
}

// UT07.26
TEST_CASE("ReloadLevel also shows the loading screen", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	RegisterTwoLevels(scenes, first, second);
	REQUIRE(scenes.LoadLevel("First"));

	REQUIRE(scenes.ReloadLevel());

	REQUIRE(scenes.IsLoadingScreenVisible());
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE_FALSE(scenes.IsLoadingScreenVisible());
}

// UT07.27
TEST_CASE("a later request wins while the loading screen is visible", "[US07][Medium]")
{
	engine::SceneManager scenes;
	Calls first;
	Calls second;
	Calls third;
	RegisterTwoLevels(scenes, first, second);
	scenes.RegisterLevel("Third", [&third] { return std::make_unique<TestLevel>(third, "Third"); });
	REQUIRE(scenes.LoadLevel("First"));

	REQUIRE(scenes.LoadLevel("Second"));
	REQUIRE(scenes.LoadLevel("Third"));
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetCurrentLevelName() == "Third");
	REQUIRE(second.loads == 0);
	REQUIRE(third.loads == 1);
}

//////////////////////////////////////////////////////////////////////////
// Medium: levels that describe themselves (US01 settings) together with persistent objects
//////////////////////////////////////////////////////////////////////////

// UT07.28
TEST_CASE("a carried player is placed at the spawn point of the next level", "[US07][Medium]")
{
	engine::SceneManager scenes;
	scenes.SetLoadingScreenDuration(0.0f);
	scenes.RegisterLevel("First", [] { return std::make_unique<SpawnLevel>("First", engine::Point{ 100.0f, 50.0f }); });
	scenes.RegisterLevel(
		"Second", [] { return std::make_unique<SpawnLevel>("Second", engine::Point{ 700.0f, 300.0f }); });
	REQUIRE(scenes.LoadLevel("First"));
	engine::GameObject* player = scenes.GetActiveScene()->FindByTag("Player");
	REQUIRE(player != nullptr);
	REQUIRE(player->GetTransform().position.x == Catch::Approx(100.0f));

	REQUIRE(scenes.LoadLevel("Second"));
	SceneManagerTestAccess::RunFrame(scenes);

	engine::GameObject* carried = scenes.GetActiveScene()->FindByTag("Player");
	REQUIRE(carried == player);
	REQUIRE(carried->GetTransform().position.x == Catch::Approx(700.0f));
	REQUIRE(carried->GetTransform().position.y == Catch::Approx(300.0f));
	REQUIRE(scenes.GetActiveScene()->GetLevelName() == "Second");
}

// UT07.29
TEST_CASE("the settings of a level do not go along to the next level", "[US07][Medium]")
{
	engine::SceneManager scenes;
	scenes.SetLoadingScreenDuration(0.0f);
	scenes.RegisterLevel("First", [] { return std::make_unique<SpawnLevel>("First", engine::Point{ 100.0f, 50.0f }); });
	scenes.RegisterLevel("Bare", [] { return std::make_unique<SpawnLevel>("Bare", engine::Point{}, false); });
	REQUIRE(scenes.LoadLevel("First"));
	REQUIRE(scenes.GetActiveScene()->FindSpawnPoint("player") != nullptr);

	REQUIRE(scenes.LoadLevel("Bare"));
	SceneManagerTestAccess::RunFrame(scenes);

	// A level without settings has no spawn point and no name of its own, but the player still comes along.
	REQUIRE(scenes.GetActiveScene()->FindSpawnPoint("player") == nullptr);
	REQUIRE(scenes.GetActiveScene()->GetLevelName().empty());
	REQUIRE(scenes.GetActiveScene()->FindByTag("Player") != nullptr);
}

// UT07.30
TEST_CASE("levels built from level files: objects are replaced, the player goes along", "[US07][US01][Medium]")
{
	const std::filesystem::path directory = std::filesystem::temp_directory_path() / "game-engine-us07";
	std::filesystem::create_directories(directory);
	const std::filesystem::path firstFile = directory / "first.json";
	const std::filesystem::path secondFile = directory / "second.json";
	WriteLevelFile(firstFile, R"({
		"version": 1, "name": "first",
		"settings": { "spawnPoints": [ { "name": "player", "x": 10, "y": 20 } ] },
		"objects": [ { "name": "OnlyInFirst", "position": { "x": 1, "y": 1 } } ]
	})");
	WriteLevelFile(secondFile, R"({
		"version": 1, "name": "second",
		"settings": { "spawnPoints": [ { "name": "player", "x": 300, "y": 400 } ] },
		"objects": [ { "name": "OnlyInSecond", "position": { "x": 2, "y": 2 } } ]
	})");

	engine::SceneManager scenes;
	scenes.SetLoadingScreenDuration(0.0f);
	const std::string first = firstFile.string();
	const std::string second = secondFile.string();
	scenes.RegisterLevel("First", [first] { return std::make_unique<FileLevel>(first); });
	scenes.RegisterLevel("Second", [second] { return std::make_unique<FileLevel>(second); });

	REQUIRE(scenes.LoadLevel("First"));
	engine::GameObject* player = scenes.GetActiveScene()->FindByTag("Player");
	REQUIRE(player != nullptr);
	REQUIRE(player->GetTransform().position.x == Catch::Approx(10.0f));
	REQUIRE(scenes.GetActiveScene()->FindByName("OnlyInFirst") != nullptr);

	REQUIRE(scenes.LoadNextLevel());
	SceneManagerTestAccess::RunFrame(scenes);

	engine::Scene* active = scenes.GetActiveScene();
	REQUIRE(scenes.GetCurrentLevelName() == "Second");
	REQUIRE(active->GetLevelName() == "second");
	REQUIRE(active->FindByName("OnlyInFirst") == nullptr);
	REQUIRE(active->FindByName("OnlyInSecond") != nullptr);
	REQUIRE(active->FindByTag("Player") == player);
	REQUIRE(player->GetTransform().position.x == Catch::Approx(300.0f));
	REQUIRE(player->GetTransform().position.y == Catch::Approx(400.0f));
}
