#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include <engine/components/BoxCollider.h>
#include <engine/components/Sprite.h>
#include <engine/level/LevelLoader.h>
#include <engine/ui/HealthBar.h>
#include <engine/world/Camera.h>
#include <engine/world/Scene.h>

namespace
{

	class TestScene : public engine::Scene
	{
	};

	std::filesystem::path TestDirectory()
	{
		const std::filesystem::path directory = std::filesystem::temp_directory_path() / "game-engine-us01";
		std::filesystem::create_directories(directory);
		return directory;
	}

	void WriteFile(const std::filesystem::path& path, const std::string& contents)
	{
		std::ofstream stream(path, std::ios::binary);
		stream << contents;
	}

	std::string CaptureErrors(const auto& action)
	{
		std::stringstream buffer;
		std::streambuf* previous = std::cerr.rdbuf(buffer.rdbuf());
		try
		{
			action();
		}
		catch (...)
		{
			std::cerr.rdbuf(previous);
			throw;
		}
		std::cerr.rdbuf(previous);
		return buffer.str();
	}

	const char* ClearingJson()
	{
		return R"({
			"version": 1,
			"name": "clearing",
			"settings": {
				"music": "assets/audio/forest.wav",
				"background": { "r": 0.1, "g": 0.2, "b": 0.3, "a": 1 },
				"spawnPoints": [ { "name": "player", "x": 50, "y": 60 } ]
			},
			"objects": [
				{
					"name": "Grove",
					"position": { "x": 100, "y": 50 },
					"children": [
						{
							"name": "Sapling",
							"position": { "x": 10, "y": 20 },
							"components": [
								{ "type": "Sprite", "texture": "assets/sprites/tree.bmp", "tint": { "r": 0.5, "g": 0.5, "b": 0.5, "a": 1 } },
								{ "type": "BoxCollider", "width": 12, "height": 8, "offset": { "x": 1, "y": 2 } }
							]
						}
					]
				},
				{
					"name": "Hero",
					"tag": "Player",
					"active": true,
					"position": { "x": 5, "y": 5 },
					"components": [
						{ "type": "Script", "name": "MissingScript" }
					]
				},
				{
					"type": "Camera",
					"name": "MainCamera",
					"zoom": 1.25
				},
				{
					"name": "Hidden",
					"active": false
				}
			]
		})";
	}

	void ExpectClearing(engine::Scene& scene)
	{
		REQUIRE(scene.GetLevelName() == "clearing");
		REQUIRE(scene.GetLevelVersion() == 1);
		REQUIRE(scene.GetMusic() == "assets/audio/forest.wav");
		REQUIRE(scene.GetBackground().r == Catch::Approx(0.1f));
		REQUIRE(scene.GetBackground().g == Catch::Approx(0.2f));
		REQUIRE(scene.GetBackground().b == Catch::Approx(0.3f));
		REQUIRE(scene.FindSpawnPoint("player") != nullptr);
		REQUIRE(scene.FindSpawnPoint("player")->position.x == Catch::Approx(50.0f));
		REQUIRE(scene.FindSpawnPoint("player")->position.y == Catch::Approx(60.0f));

		engine::GameObject* sapling = scene.FindByName("Sapling");
		REQUIRE(sapling != nullptr);
		REQUIRE(sapling->GetParent() != nullptr);
		REQUIRE(sapling->GetParent()->name == "Grove");
		const engine::Point world = sapling->GetWorldPosition();
		REQUIRE(world.x == Catch::Approx(110.0f));
		REQUIRE(world.y == Catch::Approx(70.0f));

		engine::Sprite* sprite = sapling->GetComponent<engine::Sprite>();
		REQUIRE(sprite != nullptr);
		REQUIRE(sprite->texturePath == "assets/sprites/tree.bmp");
		REQUIRE(sprite->tint.r == Catch::Approx(0.5f));

		engine::BoxCollider* collider = sapling->GetComponent<engine::BoxCollider>();
		REQUIRE(collider != nullptr);
		REQUIRE(collider->width == Catch::Approx(12.0f));
		REQUIRE(collider->height == Catch::Approx(8.0f));
		REQUIRE(collider->offset.x == Catch::Approx(1.0f));
		REQUIRE(collider->offset.y == Catch::Approx(2.0f));

		engine::GameObject* hero = scene.FindByTag("Player");
		REQUIRE(hero != nullptr);
		REQUIRE(hero->GetTransform().position.x == Catch::Approx(50.0f));
		REQUIRE(hero->GetTransform().position.y == Catch::Approx(60.0f));

		engine::Camera* camera = scene.GetMainCamera();
		REQUIRE(camera != nullptr);
		REQUIRE(camera->zoom == Catch::Approx(1.25f));
		REQUIRE(camera->backgroundColor.b == Catch::Approx(0.3f));

		engine::GameObject* hidden = scene.FindByName("Hidden");
		REQUIRE(hidden != nullptr);
		REQUIRE(hidden->active == false);
		REQUIRE(hidden->IsActiveInWorld() == false);
	}

} // namespace

// UT01.1
TEST_CASE("a level file builds hierarchy, sprites, colliders and spawn points", "[US01]")
{
	const std::filesystem::path path = TestDirectory() / "clearing.json";
	WriteFile(path, ClearingJson());

	TestScene scene;
	REQUIRE(engine::LevelLoader::Load(scene, path.string()));
	ExpectClearing(scene);
}

// UT01.2
TEST_CASE("an older level file still loads", "[US01]")
{
	const std::filesystem::path path = TestDirectory() / "legacy.json";
	WriteFile(path, R"({
		"version": 0,
		"name": "legacy",
		"objects": [ { "name": "Rock", "position": { "x": 3, "y": 4 } } ]
	})");

	TestScene scene;
	REQUIRE(engine::LevelLoader::Load(scene, path.string()));
	REQUIRE(scene.GetLevelVersion() == 0);
	REQUIRE(scene.GetMusic().empty());
	REQUIRE(scene.FindByName("Rock") != nullptr);
	REQUIRE(scene.FindByName("Rock")->GetTransform().position.x == Catch::Approx(3.0f));
	REQUIRE(scene.FindByName("Rock")->GetTransform().position.y == Catch::Approx(4.0f));
}

// UT01.3
TEST_CASE("a missing level file does not crash or change the scene", "[US01]")
{
	const std::filesystem::path path = TestDirectory() / "missing.json";
	std::filesystem::remove(path);

	TestScene scene;
	scene.CreateGameObject("Keep");

	const std::string errors = CaptureErrors([&] { REQUIRE_FALSE(engine::LevelLoader::Load(scene, path.string())); });
	REQUIRE(scene.GetObjectCount() == 1);
	REQUIRE(scene.FindByName("Keep") != nullptr);
	REQUIRE(errors.find(path.string()) != std::string::npos);
	REQUIRE(errors.find("does not exist") != std::string::npos);
}

// UT01.4
TEST_CASE("a broken level file does not crash or change the scene", "[US01]")
{
	const std::filesystem::path path = TestDirectory() / "broken.json";
	WriteFile(path, "{ this is not json");

	TestScene scene;
	scene.CreateGameObject("Keep");

	const std::string errors = CaptureErrors([&] { REQUIRE_FALSE(engine::LevelLoader::Load(scene, path.string())); });
	REQUIRE(scene.GetObjectCount() == 1);
	REQUIRE(errors.find(path.string()) != std::string::npos);
	REQUIRE(errors.find("not valid JSON") != std::string::npos);
}

// UT01.5
TEST_CASE("an unsupported level version is refused", "[US01]")
{
	const std::filesystem::path path = TestDirectory() / "future.json";
	WriteFile(path, R"({ "version": 99, "objects": [] })");

	TestScene scene;
	const std::string errors = CaptureErrors([&] { REQUIRE_FALSE(engine::LevelLoader::Load(scene, path.string())); });
	REQUIRE(scene.GetObjectCount() == 0);
	REQUIRE(errors.find("unsupported version") != std::string::npos);
	REQUIRE(errors.find(path.string()) != std::string::npos);
}

// UT01.6
TEST_CASE("a directory path is refused", "[US01]")
{
	const std::filesystem::path path = TestDirectory() / "a-directory";
	std::filesystem::create_directories(path);

	TestScene scene;
	const std::string errors = CaptureErrors([&] { REQUIRE_FALSE(engine::LevelLoader::Load(scene, path.string())); });
	REQUIRE(errors.find("directory") != std::string::npos);
}

// UT01.7
TEST_CASE("another file is another level", "[US01]")
{
	const std::filesystem::path first = TestDirectory() / "one.json";
	const std::filesystem::path second = TestDirectory() / "two.json";
	WriteFile(first, R"({ "version": 1, "name": "one", "objects": [ { "name": "OnlyOne" } ] })");
	WriteFile(second, R"({ "version": 1, "name": "two", "objects": [ { "name": "OnlyTwo" } ] })");

	TestScene loadedFirst;
	TestScene loadedSecond;
	REQUIRE(engine::LevelLoader::Load(loadedFirst, first.string()));
	REQUIRE(engine::LevelLoader::Load(loadedSecond, second.string()));
	REQUIRE(loadedFirst.FindByName("OnlyOne") != nullptr);
	REQUIRE(loadedFirst.FindByName("OnlyTwo") == nullptr);
	REQUIRE(loadedSecond.FindByName("OnlyTwo") != nullptr);
	REQUIRE(loadedSecond.GetLevelName() == "two");
}

// UT01.8
TEST_CASE("saving a scene writes the same level format, without UI", "[US01]")
{
	const std::filesystem::path source = TestDirectory() / "clearing.json";
	const std::filesystem::path saved = TestDirectory() / "clearing-saved.json";
	WriteFile(source, ClearingJson());

	TestScene scene;
	REQUIRE(engine::LevelLoader::Load(scene, source.string()));
	scene.CreateGameObject<engine::HealthBar>("HealthBar");
	REQUIRE(engine::LevelLoader::Save(scene, saved.string()));

	TestScene restored;
	REQUIRE(engine::LevelLoader::Load(restored, saved.string()));
	ExpectClearing(restored);
	REQUIRE(restored.FindByName("HealthBar") == nullptr);
}

// UT01.9
TEST_CASE("saving onto a directory fails", "[US01]")
{
	const std::filesystem::path path = TestDirectory() / "not-a-file";
	std::filesystem::create_directories(path);

	TestScene scene;
	const std::string errors = CaptureErrors([&] { REQUIRE_FALSE(engine::LevelLoader::Save(scene, path.string())); });
	REQUIRE(errors.find(path.string()) != std::string::npos);
	REQUIRE(errors.find("directory") != std::string::npos);
}

TEST_CASE("save to string and load from string round-trip", "[US01]")
{
	const std::filesystem::path path = TestDirectory() / "clearing-memory.json";
	WriteFile(path, ClearingJson());

	TestScene scene;
	REQUIRE(engine::LevelLoader::Load(scene, path.string()));
	const std::string json = engine::LevelLoader::SaveToString(scene);
	REQUIRE_FALSE(json.empty());

	TestScene restored;
	REQUIRE(engine::LevelLoader::LoadFromString(restored, json));
	ExpectClearing(restored);
}
