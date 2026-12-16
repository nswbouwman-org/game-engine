#pragma once

#include <functional>
#include <memory>
#include <string>

#include "engine/core/Clock.h"
#include "engine/core/Color.h"
#include "engine/world/SceneManager.h"

namespace engine
{

	// Defined in engine/src. Forward-declared so this header does not need their definitions.
	class RenderFacade;
	class InputFacade;
	class AudioFacade;
	class PhysicsFacade;
	class JsonFacade;
	class NavigationFacade;
	class EventQueue;
	class InputActions;
	class FpsCounter;
	class LevelEditor;
	class LevelRegistry;

	struct EngineSettings
	{
			std::string windowTitle = "Game";
			unsigned windowWidth = 1280;
			unsigned windowHeight = 720;

			// Optional image used as the window icon. On Windows the embedded exe icon wins when present;
			// this path is the fallback (and the main source on other platforms). Empty skips the file.
			std::string iconPath;

			// Seconds that one music track takes to fade into the next (US12). 0 switches at once.
			float musicCrossfadeSeconds = 1.0f;

			// Limits for gameplay speed (US06).
			float minTimeScale = 0.25f;
			float maxTimeScale = 4.0f;
	};

	// Entry point for the game developer.
	//
	//     engine::Engine engine;
	//     if (!engine.Init()) return 1;
	//     engine.GetSceneManager().RegisterScene<MyScene>("Main");
	//     engine.GetSceneManager().LoadScene("Main");
	//     engine.Run();
	//     engine.Shutdown();
	class Engine
	{
		public:
			Engine();
			~Engine(); // defined in Engine.cpp because the facades are only forward-declared here

			Engine(const Engine&) = delete;
			Engine& operator=(const Engine&) = delete;

			[[nodiscard]] bool Init(const EngineSettings& settings = {});
			void Run();
			void Shutdown();

			SceneManager& GetSceneManager();

			// US105: wire the level editor to the game's level manifest and rebind callback.
			void BindLevelEditor(LevelRegistry* registry, const std::string& manifestPath,
				std::function<void()> rebindLevels);

		private:
			void HandleEngineHotkeys();
			void StepPhysics();
			void RenderTimeScale();
			void RenderDebugDraw();
			Color GetClearColor() const;

			std::unique_ptr<RenderFacade> m_renderer;
			std::unique_ptr<InputFacade> m_input;
			std::unique_ptr<AudioFacade> m_audio;
			std::unique_ptr<PhysicsFacade> m_physics;
			std::unique_ptr<JsonFacade> m_json;
			std::unique_ptr<NavigationFacade> m_navigation; // US13
			std::unique_ptr<EventQueue> m_eventQueue;
			std::unique_ptr<InputActions> m_inputActions; // US03
			std::unique_ptr<FpsCounter> m_fpsCounter;   // US04
			std::unique_ptr<LevelEditor> m_levelEditor; // US105

			SceneManager m_sceneManager;
			Clock m_clock;
			float m_physicsAccumulator = 0.0f;
			bool m_isInitialized = false;
	};

} // namespace engine
