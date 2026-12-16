#include "engine/Engine.h"

#include <algorithm>
#include <exception>
#include <format>
#include <string>

#include "debug/FpsCounter.h"
#include "editor/LevelEditor.h"
#include "engine/core/DebugDraw.h"
#include "engine/core/Logger.h"
#include "engine/world/Camera.h"
#include "facades/AudioFacade.h"
#include "facades/InputFacade.h"
#include "facades/JsonFacade.h"
#include "facades/NavigationFacade.h"
#include "facades/PhysicsFacade.h"
#include "facades/RenderFacade.h"
#include "input/InputActions.h"
#include "services/EventQueue.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		constexpr const char* DebugFontPath = "assets/fonts/arial.ttf";

		std::string FormatTimeScale(float scale)
		{
			std::string text = std::format("{:.2f}", scale);
			if (text.back() == '0')
				text.pop_back();
			return text + "x";
		}

	} // namespace

	Engine::Engine() = default;

	Engine::~Engine()
	{
		Shutdown();
	}

	bool Engine::Init(const EngineSettings& settings)
	{
		if (m_isInitialized)
			return true;

		try
		{
			// 1. Create services. Engine owns them (unique_ptr).
			m_eventQueue = std::make_unique<EventQueue>();
			m_renderer =
				std::make_unique<RenderFacade>(settings.windowWidth, settings.windowHeight, settings.windowTitle);
			m_renderer->SetIcon(settings.iconPath);
			m_input = std::make_unique<InputFacade>(m_renderer->GetWindow());
			m_inputActions = std::make_unique<InputActions>();
			m_audio = std::make_unique<AudioFacade>();
			m_audio->SetCrossfadeDuration(settings.musicCrossfadeSeconds);
			m_physics = std::make_unique<PhysicsFacade>(*m_eventQueue);
			m_json = std::make_unique<JsonFacade>();
			m_navigation = std::make_unique<NavigationFacade>();
			m_fpsCounter = std::make_unique<FpsCounter>();
			m_levelEditor = std::make_unique<LevelEditor>();
		}
		catch (const std::exception& exception)
		{
			Logger::LogError(std::string("Engine::Init failed: ") + exception.what());
			Shutdown();
			return false;
		}

		// 2. Register with the ServiceLocator via their interfaces.
		ServiceLocator::Provide<IRenderFacade>(m_renderer.get());
		ServiceLocator::Provide<IInputFacade>(m_input.get());
		ServiceLocator::Provide<InputActions>(m_inputActions.get());
		ServiceLocator::Provide<IAudioFacade>(m_audio.get());
		ServiceLocator::Provide<IPhysicsFacade>(m_physics.get());
		ServiceLocator::Provide<IJsonFacade>(m_json.get());
		ServiceLocator::Provide<INavigationFacade>(m_navigation.get());
		ServiceLocator::Provide<EventQueue>(m_eventQueue.get());
		ServiceLocator::Provide<Clock>(&m_clock);

		m_clock.SetTimeScaleLimits(settings.minTimeScale, settings.maxTimeScale);

		m_isInitialized = true;
		Logger::Log("Engine started");
		return true;
	}

	void Engine::Run()
	{
		if (!m_isInitialized)
		{
			Logger::LogError("Engine::Run: call Init() first");
			return;
		}

		// The game loop. The order is deliberate; see docs/ARCHITECTURE.md.
		while (m_renderer->IsOpen() && !m_input->IsCloseRequested())
		{
			m_clock.Tick(); // 1. measure time
			m_input->Poll(); // 2. read input
			HandleEngineHotkeys(); //    engine hotkeys

			Scene* activeScene = m_sceneManager.GetActiveScene();
			const bool editing = m_levelEditor != nullptr && m_levelEditor->IsOpen();
			if (editing)
				m_clock.SetPaused(true);

			if (activeScene != nullptr && m_levelEditor != nullptr)
				m_levelEditor->Update(*activeScene, m_clock.GetUnscaledDeltaTime());

			// Design mode freezes gameplay.
			if (!editing)
				m_sceneManager.Update(m_clock.GetDeltaTime()); // 3. game code (OnStart/OnUpdate)

			if (!editing)
				StepPhysics(); // 4. fixed-step physics
			m_eventQueue->Dispatch(); // 5. dispatch events

			m_renderer->BeginFrame(GetClearColor()); // 6. draw
			m_sceneManager.Render();
			RenderDebugDraw(); // NPC routes and states (US13), on top of the world
			if (activeScene != nullptr && m_levelEditor != nullptr)
				m_levelEditor->Render(*activeScene);
			RenderTimeScale();
			m_fpsCounter->Update(
				m_clock.GetUnscaledDeltaTime(), activeScene != nullptr ? activeScene->GetActiveObjectCount() : 0);
			m_fpsCounter->Render();
			m_renderer->EndFrame();

			m_sceneManager.EndFrame(m_clock.GetUnscaledDeltaTime()); // 7. cleanup and switch scenes
			m_audio->Update(m_clock.GetUnscaledDeltaTime());         //    music fades (US12), also while paused
		}
	}

	void Engine::Shutdown()
	{
		// Scene first: components still use the facades in OnDestroy.
		m_sceneManager.UnloadActiveScene();

		// Then unregister services, in reverse order.
		ServiceLocator::Provide<Clock>(nullptr);
		ServiceLocator::Provide<EventQueue>(nullptr);
		ServiceLocator::Provide<INavigationFacade>(nullptr);
		ServiceLocator::Provide<IJsonFacade>(nullptr);
		ServiceLocator::Provide<IPhysicsFacade>(nullptr);
		ServiceLocator::Provide<IAudioFacade>(nullptr);
		ServiceLocator::Provide<InputActions>(nullptr);
		ServiceLocator::Provide<IInputFacade>(nullptr);
		ServiceLocator::Provide<IRenderFacade>(nullptr);

		m_levelEditor.reset();
		m_fpsCounter.reset();
		m_navigation.reset();
		m_json.reset();
		m_physics.reset();
		m_audio.reset();
		m_inputActions.reset();
		m_input.reset();
		m_renderer.reset();
		m_eventQueue.reset();
		m_isInitialized = false;
	}

	SceneManager& Engine::GetSceneManager()
	{
		return m_sceneManager;
	}

	void Engine::BindLevelEditor(LevelRegistry* registry, const std::string& manifestPath,
		std::function<void()> rebindLevels)
	{
		if (m_levelEditor == nullptr)
			return;
		m_levelEditor->Bind(&m_sceneManager, registry, manifestPath, std::move(rebindLevels));
	}

	void Engine::HandleEngineHotkeys()
	{
		// Engine hotkeys, handled before game code sees input.
		if (m_input->IsKeyPressed(KeyCode::F1))
			m_fpsCounter->Toggle();
		if (m_input->IsKeyPressed(KeyCode::F2))
			DebugDraw::SetEnabled(!DebugDraw::IsEnabled());
		if (m_input->IsKeyPressed(KeyCode::PageUp))
			m_clock.SetTimeScale(m_clock.GetTimeScale() * 2.0f);
		if (m_input->IsKeyPressed(KeyCode::PageDown))
			m_clock.SetTimeScale(m_clock.GetTimeScale() / 2.0f);
		if (m_input->IsKeyPressed(KeyCode::Home))
			m_clock.SetTimeScale(1.0f);
		if (m_input->IsKeyPressed(KeyCode::P) && (m_levelEditor == nullptr || !m_levelEditor->IsOpen()))
			m_clock.SetPaused(!m_clock.IsPaused());
		if (m_input->IsKeyPressed(KeyCode::F2) && m_levelEditor != nullptr)
		{
			const bool wasOpen = m_levelEditor->IsOpen();
			m_levelEditor->Toggle(m_sceneManager.GetActiveScene());
			if (m_levelEditor->IsOpen() && !wasOpen)
				m_clock.SetPaused(true);
			else if (!m_levelEditor->IsOpen())
				m_clock.SetPaused(false);
		}
	}

	Color Engine::GetClearColor() const
	{
		// The world under a pause menu still supplies the clear color (US02).
		if (const Scene* scene = m_sceneManager.GetBaseScene())
		{
			if (const Camera* camera = scene->GetMainCamera())
				return camera->backgroundColor;
		}
		return Color{ 0.0f, 0.0f, 0.0f, 1.0f };
	}

	void Engine::StepPhysics()
	{
		// Box2D is most stable with a fixed timestep. Accumulate deltaTime and
		// step physics while a whole fixed step fits in the accumulator.
		const float fixedDeltaTime = m_clock.GetFixedDeltaTime();
		m_physicsAccumulator += m_clock.GetDeltaTime();
		m_physicsAccumulator = std::min(m_physicsAccumulator, 0.25f); // never catch up more than 0.25 s

		while (m_physicsAccumulator >= fixedDeltaTime)
		{
			m_physics->Step(fixedDeltaTime);
			m_physicsAccumulator -= fixedDeltaTime;
		}
	}

	void Engine::RenderDebugDraw()
	{
		// DebugDraw uses world pixels, so draw it from the camera of the world (also under a pause menu).
		const Scene* scene = m_sceneManager.GetBaseScene();
		const Camera* camera = scene != nullptr ? scene->GetMainCamera() : nullptr;
		if (DebugDraw::IsEnabled() && camera != nullptr)
		{
			m_renderer->SetWorldView(camera->GetWorldPosition(), camera->zoom);
			DebugDraw::Render();
		}
		DebugDraw::Clear();
	}

	void Engine::RenderTimeScale()
	{
		const std::string text = m_clock.IsPaused() ? "0x (pause)" : FormatTimeScale(m_clock.GetTimeScale());
		const Point windowSize = m_renderer->GetWindowSize();

		m_renderer->SetScreenView();
		m_renderer->DrawText(text, DebugFontPath, 20, { 10.0f, windowSize.y - 30.0f }, Color{ 1.0f, 1.0f, 1.0f, 1.0f });
	}

} // namespace engine
