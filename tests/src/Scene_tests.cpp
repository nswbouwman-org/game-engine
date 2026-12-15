#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string>
#include <thread>
#include <vector>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>

#include <catch2/catch_test_macros.hpp>

#include <engine/input/Input.h>
#include <engine/world/Scene.h>
#include <engine/world/SceneManager.h>

#include "facades/IInputFacade.h"
#include "mocks/MockInputFacade.h"
#include "mocks/SceneManagerTestAccess.h"
#include "mocks/ServiceLocatorGuard.h"

#pragma comment(lib, "psapi.lib")

using engine::SceneManagerTestAccess;

namespace
{

	struct SceneCalls
	{
			int loads = 0;
			int starts = 0;
			int updates = 0;
			int unloads = 0;
	};

	// A scene that keeps a block of memory, so a leak shows up in the process working set.
	class HeavyScene : public engine::Scene
	{
		public:
			HeavyScene(SceneCalls& calls, bool allocate)
				: m_calls(calls)
				, m_allocate(allocate)
			{
			}

			void OnLoad() override
			{
				++m_calls.loads;
				CreateGameObject("Marker");
				if (m_allocate)
					m_block.assign(4 * 1024 * 1024, std::uint8_t{ 1 });
			}

			void OnStart() override { ++m_calls.starts; }

			void OnUpdate(float /*deltaTime*/) override { ++m_calls.updates; }

			void OnUnload() override { ++m_calls.unloads; }

		private:
			SceneCalls& m_calls;
			bool m_allocate;
			std::vector<std::uint8_t> m_block;
	};

	// OnLoad waits until the test releases it, so the test can see that the main thread kept running.
	class GatedScene : public engine::Scene
	{
		public:
			GatedScene(std::atomic<bool>& started, std::atomic<bool>& release, int& loads)
				: m_started(started)
				, m_release(release)
				, m_loads(loads)
			{
			}

			void OnLoad() override
			{
				m_started.store(true);
				for (int i = 0; i < 500 && !m_release.load(); ++i)
					std::this_thread::sleep_for(std::chrono::milliseconds(1));
				++m_loads;
				CreateGameObject("Loaded");
			}

		private:
			std::atomic<bool>& m_started;
			std::atomic<bool>& m_release;
			int& m_loads;
	};

	std::size_t PrivateBytes()
	{
		PROCESS_MEMORY_COUNTERS_EX counters{};
		counters.cb = sizeof(counters);
		if (!GetProcessMemoryInfo(
				GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&counters), sizeof(counters)))
			return 0;
		return static_cast<std::size_t>(counters.PrivateUsage);
	}

} // namespace

// US02 Medium: OnLoad, OnStart, OnUpdate, OnUnload.
TEST_CASE("a scene runs OnLoad, OnStart once, OnUpdate every frame and OnUnload", "[US02][Medium]")
{
	engine::SceneManager scenes;
	SceneCalls menu;
	SceneCalls play;
	scenes.RegisterScene("Menu", [&menu] { return std::make_unique<HeavyScene>(menu, false); });
	scenes.RegisterScene("Play", [&play] { return std::make_unique<HeavyScene>(play, false); });

	REQUIRE(scenes.LoadScene("Menu"));
	SceneManagerTestAccess::RunFrame(scenes);
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(menu.loads == 1);
	REQUIRE(menu.starts == 1);
	REQUIRE(menu.updates == 2);
	REQUIRE(menu.unloads == 0);

	REQUIRE(scenes.LoadScene("Play"));
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(menu.unloads == 1);
	REQUIRE(play.loads == 1);
	REQUIRE(play.starts == 1);
	REQUIRE(play.updates == 1);
	REQUIRE(scenes.GetActiveScene()->FindByName("Marker") != nullptr);
	REQUIRE(scenes.GetSceneCount() == 1);
}

// US02 Minimum: an unknown name does not change the active scene.
TEST_CASE("pushing an unknown scene fails and the current scene stays", "[US02][Minimum]")
{
	engine::SceneManager scenes;
	SceneCalls menu;
	scenes.RegisterScene("Menu", [&menu] { return std::make_unique<HeavyScene>(menu, false); });
	REQUIRE(scenes.LoadScene("Menu"));

	REQUIRE_FALSE(scenes.PushScene("Missing"));
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetSceneCount() == 1);
	REQUIRE(scenes.GetActiveScene()->GetName() == "Menu");
	REQUIRE(menu.unloads == 0);
}

// US02 Maximum: a scene can sit on top of another one, like a pause menu.
TEST_CASE("a scene pushed on top pauses the one below and pop resumes it", "[US02][Maximum]")
{
	engine::SceneManager scenes;
	SceneCalls play;
	SceneCalls pause;
	scenes.RegisterScene("Play", [&play] { return std::make_unique<HeavyScene>(play, false); });
	scenes.RegisterScene("Pause", [&pause] { return std::make_unique<HeavyScene>(pause, false); });
	REQUIRE(scenes.LoadScene("Play"));
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.PushScene("Pause"));
	// The push lands at the end of the frame. The level is still on top until then.
	REQUIRE(scenes.GetSceneCount() == 1);
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetSceneCount() == 2);
	REQUIRE(scenes.GetActiveScene()->GetName() == "Pause");
	REQUIRE(scenes.GetBaseScene()->GetName() == "Play");
	REQUIRE(scenes.GetBaseScene()->FindByName("Marker") != nullptr);
	REQUIRE(pause.loads == 1);
	REQUIRE(pause.starts == 1);
	REQUIRE(play.unloads == 0);

	const int playUpdates = play.updates;
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(play.updates == playUpdates);
	REQUIRE(pause.updates == 2);
	REQUIRE(play.starts == 1);

	REQUIRE(scenes.PopScene());
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(scenes.GetSceneCount() == 1);
	REQUIRE(scenes.GetActiveScene()->GetName() == "Play");
	REQUIRE(pause.unloads == 1);
	REQUIRE(play.loads == 1);
	REQUIRE(play.starts == 1);
	REQUIRE(play.updates == playUpdates + 1);
}

TEST_CASE("popping the only scene does nothing", "[US02][Maximum]")
{
	engine::SceneManager scenes;
	SceneCalls menu;
	scenes.RegisterScene("Menu", [&menu] { return std::make_unique<HeavyScene>(menu, false); });
	REQUIRE(scenes.LoadScene("Menu"));

	REQUIRE_FALSE(scenes.PopScene());
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(scenes.GetSceneCount() == 1);
	REQUIRE(menu.unloads == 0);
}

// US02 Medium: ten round trips must not keep the scenes' memory.
TEST_CASE("switching scenes ten times returns memory to the same level", "[US02][Medium]")
{
	engine::SceneManager scenes;
	SceneCalls first;
	SceneCalls second;
	scenes.RegisterScene("First", [&first] { return std::make_unique<HeavyScene>(first, true); });
	scenes.RegisterScene("Second", [&second] { return std::make_unique<HeavyScene>(second, true); });

	REQUIRE(scenes.LoadScene("First"));
	REQUIRE(scenes.LoadScene("Second"));
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(scenes.LoadScene("First"));
	SceneManagerTestAccess::RunFrame(scenes);

	const std::size_t baseline = PrivateBytes();
	REQUIRE(baseline > 0);

	for (int round = 0; round < 10; ++round)
	{
		REQUIRE(scenes.LoadScene("Second"));
		SceneManagerTestAccess::RunFrame(scenes);
		REQUIRE(scenes.LoadScene("First"));
		SceneManagerTestAccess::RunFrame(scenes);
	}

	const std::size_t after = PrivateBytes();
	REQUIRE(scenes.GetActiveScene()->GetObjectCount() == 1);
	REQUIRE(first.loads == 12);
	REQUIRE(second.loads == 11);
	REQUIRE(first.unloads == 11);
	REQUIRE(second.unloads == 11);

	const double low = static_cast<double>(baseline) * 0.95;
	const double high = static_cast<double>(baseline) * 1.05;
	REQUIRE(static_cast<double>(after) >= low);
	REQUIRE(static_cast<double>(after) <= high);
}

// US02 Maximum: the next scene is loaded while the loading screen is still up, without blocking the frame.
TEST_CASE("the next scene loads in the background while the loading screen stays up", "[US02][Maximum]")
{
	std::atomic<bool> started{ false };
	std::atomic<bool> release{ false };
	int slowLoads = 0;

	engine::SceneManager scenes;
	SceneCalls first;
	scenes.RegisterLevel("First", [&first] { return std::make_unique<HeavyScene>(first, false); });
	scenes.RegisterLevel("Second", [&started, &release, &slowLoads]
		{ return std::make_unique<GatedScene>(started, release, slowLoads); });
	scenes.SetLoadingScreenDuration(0.5f);

	REQUIRE(scenes.LoadLevel("First"));
	REQUIRE(scenes.LoadLevel("Second"));

	const auto frameStart = std::chrono::steady_clock::now();
	SceneManagerTestAccess::RunFrame(scenes, 0.1f);
	const auto frameMs = std::chrono::duration_cast<std::chrono::milliseconds>(
		std::chrono::steady_clock::now() - frameStart)
							 .count();

	// OnLoad waits until release. If it ran on this thread, the frame would have stalled.
	REQUIRE(frameMs < 200);
	for (int i = 0; i < 200 && !started.load(); ++i)
		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	REQUIRE(started.load());
	REQUIRE(slowLoads == 0);
	REQUIRE(scenes.IsLoadingScreenVisible());
	REQUIRE(scenes.GetCurrentLevelName() == "First");

	release.store(true);
	for (int i = 0; i < 500 && slowLoads == 0; ++i)
		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	REQUIRE(slowLoads == 1);
	REQUIRE(scenes.GetCurrentLevelName() == "First");

	SceneManagerTestAccess::RunFrame(scenes, 0.5f);
	REQUIRE_FALSE(scenes.IsLoadingScreenVisible());
	REQUIRE(scenes.GetCurrentLevelName() == "Second");
	REQUIRE(scenes.GetActiveScene()->FindByName("Loaded") != nullptr);
}

namespace
{

	// Counts a new left click. Buttons use the same query.
	class ClickScene : public engine::Scene
	{
		public:
			explicit ClickScene(int& clicks)
				: m_clicks(clicks)
			{
			}

			void OnUpdate(float /*deltaTime*/) override
			{
				if (engine::Input::GetMouseButtonDown(engine::MouseButton::Left))
					++m_clicks;
			}

		private:
			int& m_clicks;
	};

	class SwitchOnClickScene : public ClickScene
	{
		public:
			using ClickScene::ClickScene;

			void OnUpdate(float deltaTime) override
			{
				if (engine::Input::GetMouseButtonDown(engine::MouseButton::Left))
					GetSceneManager()->LoadScene("Arrived");
				ClickScene::OnUpdate(deltaTime);
			}
	};

	class PopOnClickScene : public ClickScene
	{
		public:
			using ClickScene::ClickScene;

			void OnUpdate(float deltaTime) override
			{
				if (engine::Input::GetMouseButtonDown(engine::MouseButton::Left))
					GetSceneManager()->PopScene();
				ClickScene::OnUpdate(deltaTime);
			}
	};

} // namespace

TEST_CASE("the scene a click switches to does not run that same click", "[US02]")
{
	test::MockInputFacade input;
	test::ServiceLocatorGuard<engine::IInputFacade> guard(&input);

	int menuClicks = 0;
	int quitClicks = 0;
	engine::SceneManager scenes;
	scenes.RegisterScene("Menu", [&menuClicks] { return std::make_unique<SwitchOnClickScene>(menuClicks); });
	scenes.RegisterScene("Arrived", [&quitClicks] { return std::make_unique<ClickScene>(quitClicks); });

	REQUIRE(scenes.LoadScene("Menu"));
	input.Press(engine::MouseButton::Left);
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(menuClicks == 1);
	REQUIRE(quitClicks == 0);
	REQUIRE(scenes.GetActiveScene()->GetName() == "Arrived");

	// Still held: that is the same press, not a new one.
	input.NextFrame();
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(quitClicks == 0);

	input.Release(engine::MouseButton::Left);
	input.NextFrame();
	input.Press(engine::MouseButton::Left);
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(quitClicks == 1);
}

TEST_CASE("popping a scene does not give the click to the scene underneath", "[US02]")
{
	test::MockInputFacade input;
	test::ServiceLocatorGuard<engine::IInputFacade> guard(&input);

	int levelClicks = 0;
	int pauseClicks = 0;
	engine::SceneManager scenes;
	scenes.RegisterScene("Level", [&levelClicks] { return std::make_unique<ClickScene>(levelClicks); });
	scenes.RegisterScene("Pause", [&pauseClicks] { return std::make_unique<PopOnClickScene>(pauseClicks); });

	REQUIRE(scenes.LoadScene("Level"));
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(scenes.PushScene("Pause"));
	SceneManagerTestAccess::RunFrame(scenes);
	REQUIRE(levelClicks == 0);
	REQUIRE(pauseClicks == 0);

	input.Press(engine::MouseButton::Left);
	SceneManagerTestAccess::RunFrame(scenes);

	REQUIRE(pauseClicks == 1);
	REQUIRE(levelClicks == 0);
	REQUIRE(scenes.GetSceneCount() == 1);
	REQUIRE(scenes.GetActiveScene()->GetName() == "Level");
}
