#pragma once

#include <memory>
#include <string>

#include "engine/core/Clock.h"
#include "engine/core/Color.h"
#include "engine/world/SceneManager.h"

namespace engine
{

	// Alleen vooruit gedeclareerd: deze klassen gebruiken SFML en Box2D
	// en mogen daarom niet in een publieke header worden geïncludeerd.
	class RenderFacade;
	class InputFacade;
	class AudioFacade;
	class PhysicsFacade;
	class EventQueue;
	class FpsCounter;
	class LevelEditor;

	struct EngineSettings
	{
			std::string windowTitle = "Game";
			unsigned windowWidth = 1280;
			unsigned windowHeight = 720;

			// Grenzen voor de gameplay-snelheid (US06).
			float minTimeScale = 0.25f;
			float maxTimeScale = 4.0f;
	};

	// Ingang voor de gamedeveloper.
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
			~Engine(); // staat in Engine.cpp, omdat de facades hier alleen vooruit gedeclareerd zijn

			Engine(const Engine&) = delete;
			Engine& operator=(const Engine&) = delete;

			[[nodiscard]] bool Init(const EngineSettings& settings = {});
			void Run();
			void Shutdown();

			SceneManager& GetSceneManager();

		private:
			void HandleEngineHotkeys();
			void StepPhysics();
			void RenderTimeScale();
			Color GetClearColor() const;

			std::unique_ptr<RenderFacade> m_renderer;
			std::unique_ptr<InputFacade> m_input;
			std::unique_ptr<AudioFacade> m_audio;
			std::unique_ptr<PhysicsFacade> m_physics;
			std::unique_ptr<EventQueue> m_eventQueue;
			std::unique_ptr<FpsCounter> m_fpsCounter;   // US04
			std::unique_ptr<LevelEditor> m_levelEditor; // US105

			SceneManager m_sceneManager;
			Clock m_clock;
			float m_physicsAccumulator = 0.0f;
			bool m_isInitialized = false;
	};

} // namespace engine
