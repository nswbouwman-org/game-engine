#include "engine/world/SceneManager.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <exception>
#include <utility>

#include "engine/core/Color.h"
#include "engine/core/Logger.h"
#include "engine/core/Point.h"
#include "facades/IAudioFacade.h"
#include "facades/IRenderFacade.h"
#include "input/ClickClaim.h"
#include "level/LevelLoadScope.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		constexpr int LoadingDotCount = 8;
		constexpr const char* LoadingFontPath = "assets/sprites/ui/font_white.png";
		constexpr int LoadingGlyphHeight = 6;
		constexpr int LoadingGlyphAdvance = 5;
		constexpr float LoadingGlyphScale = 5.0f;

		// White Text2 row: white face, grey shadow. V is drawn before U.
		struct LoadingGlyph
		{
				char character;
				int x;
				int y;
				int width;
		};

		constexpr LoadingGlyph LoadingGlyphs[] = {
			{ 'A', 1, 0, 4 }, { 'B', 6, 0, 4 },  { 'C', 11, 0, 4 }, { 'D', 16, 0, 4 }, { 'E', 21, 0, 4 },
			{ 'F', 26, 0, 4 }, { 'G', 31, 0, 4 }, { 'H', 36, 0, 4 }, { 'I', 41, 0, 3 }, { 'J', 46, 0, 4 },
			{ 'K', 1, 6, 4 }, { 'L', 6, 6, 4 },  { 'M', 11, 6, 4 }, { 'N', 16, 6, 4 }, { 'O', 21, 6, 4 },
			{ 'P', 26, 6, 4 }, { 'Q', 31, 6, 4 }, { 'R', 36, 6, 4 }, { 'S', 41, 6, 4 }, { 'T', 46, 6, 4 },
			{ 'V', 1, 12, 4 }, { 'U', 6, 12, 4 }, { 'W', 11, 12, 4 }, { 'X', 16, 12, 4 }, { 'Y', 21, 12, 4 },
			{ 'Z', 26, 12, 4 },
			{ '1', 1, 18, 3 }, { '2', 6, 18, 4 }, { '3', 11, 18, 4 }, { '4', 16, 18, 4 }, { '5', 21, 18, 4 },
			{ '6', 26, 18, 4 }, { '7', 31, 18, 4 }, { '8', 36, 18, 4 }, { '9', 41, 18, 4 }, { '0', 46, 18, 4 },
		};

		char LoadingUpper(char character)
		{
			if (character >= 'a' && character <= 'z')
				return static_cast<char>(character - 'a' + 'A');
			return character;
		}

		const LoadingGlyph* FindLoadingGlyph(char character)
		{
			for (const LoadingGlyph& glyph : LoadingGlyphs)
			{
				if (glyph.character == character)
					return &glyph;
			}
			return nullptr;
		}

		// "Level12" is shown as "Loading Level 12". A name with no digits stays as it is.
		std::string LoadingMessage(const std::string& levelName)
		{
			std::string word;
			std::string number;
			for (char character : levelName)
			{
				if (character >= '0' && character <= '9')
					number.push_back(character);
				else
					word.push_back(character);
			}
			if (number.empty())
				return "Loading " + levelName;
			return "Loading " + word + " " + number;
		}

		float LoadingAdvance(char character)
		{
			if (character == ' ')
				return 4.0f * LoadingGlyphScale;
			if (FindLoadingGlyph(character) == nullptr)
				return 0.0f;
			return static_cast<float>(LoadingGlyphAdvance) * LoadingGlyphScale;
		}

		// Centered on the screen. The sheet colors are kept, so the tint stays white.
		void DrawLoadingLabel(IRenderFacade* renderer, const std::string& text, Point center)
		{
			float width = 0.0f;
			for (char raw : text)
				width += LoadingAdvance(LoadingUpper(raw));

			float cursor = center.x - width * 0.5f;
			const Color keepSheet{ 1.0f, 1.0f, 1.0f, 1.0f };
			for (char raw : text)
			{
				const char character = LoadingUpper(raw);
				const float advance = LoadingAdvance(character);
				const LoadingGlyph* glyph = character == ' ' ? nullptr : FindLoadingGlyph(character);
				if (glyph != nullptr)
				{
					renderer->DrawSprite(LoadingFontPath, { cursor + advance * 0.5f, center.y }, 0.0f,
						{ LoadingGlyphScale, LoadingGlyphScale }, keepSheet,
						{ glyph->x, glyph->y, glyph->width, LoadingGlyphHeight });
				}
				cursor += advance;
			}
		}

	} // namespace

	void SceneManager::AppendPersistent(Scene::PersistentObjects& carried, Scene::PersistentObjects part)
	{
		if (part.mainCamera != nullptr)
			carried.mainCamera = part.mainCamera;
		for (auto& object : part.objects)
			carried.objects.push_back(std::move(object));
	}

	SceneManager::~SceneManager()
	{
		// Join a load that is still running, so its thread does not touch this object after it is gone.
		AbandonBackgroundLoad(false);
	}

	void SceneManager::RegisterScene(const std::string& sceneName, SceneFactory factory)
	{
		if (!factory)
		{
			Logger::LogError("RegisterScene: no factory for scene '" + sceneName + "'");
			return;
		}
		m_factories[sceneName] = std::move(factory);
	}

	bool SceneManager::LoadScene(const std::string& sceneName)
	{
		if (m_catchingUp)
			return false;

		if (!m_factories.contains(sceneName))
		{
			Logger::LogError("Unknown scene '" + sceneName + "'. The current scene stays active.");
			return false;
		}

		// The last request wins: a scene replaces a level that is still waiting behind the loading screen.
		m_pendingLevel.clear();
		m_pendingPush.clear();
		m_pendingPop = false;
		m_hasPendingUnload = false;

		// Load the first scene immediately; a switch happens at end of frame.
		if (m_stack.empty())
			SwitchTo(sceneName, false);
		else
			m_pendingScene = sceneName;
		return true;
	}

	Scene* SceneManager::GetActiveScene() const
	{
		return m_stack.empty() ? nullptr : m_stack.back().get();
	}

	Scene* SceneManager::GetBaseScene() const
	{
		return m_stack.empty() ? nullptr : m_stack.front().get();
	}

	std::size_t SceneManager::GetSceneCount() const
	{
		return m_stack.size();
	}

	bool SceneManager::PushScene(const std::string& sceneName)
	{
		if (m_catchingUp)
			return false;

		if (!m_factories.contains(sceneName))
		{
			Logger::LogError("Unknown scene '" + sceneName + "'. The current scene stays active.");
			return false;
		}

		m_pendingPop = false;
		m_pendingPush = sceneName;

		// Nothing is running yet, so there is no frame to wait for.
		if (m_stack.empty() && m_pendingScene.empty() && m_pendingLevel.empty())
		{
			m_pendingPush.clear();
			PushNow(sceneName);
		}
		return true;
	}

	bool SceneManager::PopScene()
	{
		if (m_catchingUp)
			return false;

		if (m_stack.size() <= 1)
		{
			Logger::LogWarning("PopScene: there is no scene under the current one.");
			return false;
		}

		m_pendingPush.clear();
		m_pendingPop = true;
		return true;
	}

	void SceneManager::RegisterLevel(const std::string& levelName, SceneFactory factory)
	{
		if (!factory)
		{
			Logger::LogError("RegisterLevel: no factory for level '" + levelName + "'");
			return;
		}

		RegisterScene(levelName, std::move(factory));

		// Registering a name again replaces its factory but keeps its place in the order.
		if (FindLevelIndex(levelName) == m_levelOrder.size())
			m_levelOrder.push_back(levelName);
	}

	bool SceneManager::LoadLevel(const std::string& levelName)
	{
		if (m_catchingUp)
			return false;

		if (FindLevelIndex(levelName) == m_levelOrder.size())
		{
			Logger::LogError("Unknown level '" + levelName + "'. The current level stays active.");
			return false;
		}

		m_pendingScene.clear();
		m_pendingPush.clear();
		m_pendingPop = false;
		m_hasPendingUnload = false;

		// Nothing to hide behind a loading screen yet, so the first level loads at once.
		if (m_stack.empty())
		{
			SwitchTo(levelName, true);
			return true;
		}

		// A new request starts the loading screen. A second request while it is visible only changes the target.
		if (m_pendingLevel.empty())
		{
			m_loadingElapsed = 0.0f;
			m_hasDrawnLoadingScreen = false;
		}
		m_pendingLevel = levelName;
		return true;
	}

	bool SceneManager::LoadNextLevel()
	{
		if (!HasNextLevel())
		{
			Logger::LogWarning("LoadNextLevel: there is no level after '" + m_currentLevel + "'.");
			return false;
		}

		return LoadLevel(m_levelOrder[FindLevelIndex(m_currentLevel) + 1]);
	}

	bool SceneManager::ReloadLevel()
	{
		if (m_currentLevel.empty())
		{
			Logger::LogWarning("ReloadLevel: no level is loaded.");
			return false;
		}

		// A copy: LoadLevel must not read a name that changes while it works.
		const std::string levelName = m_currentLevel;
		return LoadLevel(levelName);
	}

	void SceneManager::UnloadLevel()
	{
		if (m_catchingUp)
			return;

		if (m_currentLevel.empty())
		{
			Logger::LogWarning("UnloadLevel: no level is loaded.");
			return;
		}

		// At the end of the frame, so the script that asks for it can finish its frame.
		m_pendingScene.clear();
		m_pendingLevel.clear();
		m_pendingPush.clear();
		m_pendingPop = false;
		m_hasPendingUnload = true;
	}

	const std::string& SceneManager::GetCurrentLevelName() const
	{
		return m_currentLevel;
	}

	std::size_t SceneManager::GetLevelCount() const
	{
		return m_levelOrder.size();
	}

	bool SceneManager::HasNextLevel() const
	{
		const std::size_t index = FindLevelIndex(m_currentLevel);
		return index < m_levelOrder.size() && index + 1 < m_levelOrder.size();
	}

	const std::vector<std::string>& SceneManager::GetLevelOrder() const
	{
		return m_levelOrder;
	}

	void SceneManager::ClearLevelRegistrations()
	{
		for (const std::string& levelName : m_levelOrder)
			m_factories.erase(levelName);
		m_levelOrder.clear();
	}

	void SceneManager::SetLoadingScreenDuration(float seconds)
	{
		m_loadingScreenSeconds = std::max(0.0f, seconds);
	}

	bool SceneManager::IsLoadingScreenVisible() const
	{
		return !m_pendingLevel.empty();
	}

	void SceneManager::Update(float deltaTime)
	{
		// Only the top scene runs. A level under a pause menu, and a level behind the loading screen, stands still.
		if (m_pendingLevel.empty() && !m_stack.empty())
			m_stack.back()->Update(deltaTime);
	}

	void SceneManager::Render()
	{
		if (!m_pendingLevel.empty())
		{
			RenderLoadingScreen();
			m_hasDrawnLoadingScreen = true;
			return;
		}

		// Bottom to top, so a pause menu is drawn over the level (US02).
		for (const auto& scene : m_stack)
			scene->Render();
	}

	void SceneManager::EndFrame(float unscaledDeltaTime)
	{
		for (const auto& scene : m_stack)
			scene->RemoveDestroyedObjects();

		if (m_hasPendingUnload)
		{
			m_hasPendingUnload = false;
			UnloadActiveScene();
		}

		// A scene that arrives this frame still gets its first OnStart and OnUpdate before the frame ends.
		// The click already read this frame stays with the scene that was active during Update.
		// A level installed behind the loading screen does not: its first update is the next frame (US07).
		bool startTopScene = false;

		if (!m_pendingScene.empty())
		{
			const std::string next = m_pendingScene;
			m_pendingScene.clear();
			SwitchTo(next, false);
			startTopScene = true;
		}

		if (!m_pendingLevel.empty())
		{
			// Real time, so pausing or slow motion (US06) does not change how long the screen stays.
			m_loadingElapsed += unscaledDeltaTime;

			if (m_hasDrawnLoadingScreen)
			{
				if (!m_backgroundLoad.active || m_backgroundLoad.name != m_pendingLevel)
				{
					if (m_backgroundLoad.active)
						AbandonBackgroundLoad(true);
					BeginBackgroundLoad();
				}

				// A duration of 0 finishes in this frame. A longer screen keeps animating until the
				// background load is done. The timer is game time, so a fast run of frames can reach it
				// before the worker has been scheduled: wait a moment, then keep drawing if it is still busy.
				const bool timeUp = m_loadingElapsed >= m_loadingScreenSeconds;
				bool ready = false;
				if (m_backgroundLoad.active)
				{
					const auto status = m_backgroundLoad.future.wait_for(
						timeUp ? std::chrono::milliseconds(20) : std::chrono::seconds(0));
					ready = status == std::future_status::ready;
				}
				if (m_backgroundLoad.active && timeUp && (m_loadingScreenSeconds == 0.0f || ready))
				{
					std::unique_ptr<Scene> loaded;
					const std::string loadedName = m_backgroundLoad.name;
					try
					{
						loaded = m_backgroundLoad.future.get();
					}
					catch (const std::exception& exception)
					{
						Logger::LogError(std::string("Scene load failed: ") + exception.what());
					}
					if (m_backgroundLoad.thread.joinable())
						m_backgroundLoad.thread.join();
					m_backgroundLoad.active = false;
					m_backgroundLoad.name.clear();

					m_pendingLevel.clear();
					m_hasDrawnLoadingScreen = false;
					m_loadingElapsed = 0.0f;

					if (loaded != nullptr)
						InstallLoadedScene(std::move(loaded), loadedName);
				}
			}
		}

		// Overlay changes wait until a level load has finished, so they land on the new scene.
		if (m_pendingLevel.empty())
		{
			if (m_pendingPop)
			{
				m_pendingPop = false;
				PopNow();
				startTopScene = true;
			}
			if (!m_pendingPush.empty())
			{
				const std::string next = m_pendingPush;
				m_pendingPush.clear();
				PushNow(next);
				startTopScene = true;
			}
		}

		if (startTopScene && !m_stack.empty())
		{
			m_catchingUp = true;
			const ClickClaim claim;
			m_stack.back()->Update(unscaledDeltaTime);
			m_catchingUp = false;
		}
	}

	void SceneManager::UnloadActiveScene()
	{
		AbandonBackgroundLoad(false);
		m_pendingScene.clear();
		m_pendingLevel.clear();
		m_pendingPush.clear();
		m_pendingPop = false;
		m_hasPendingUnload = false;
		m_hasDrawnLoadingScreen = false;
		m_loadingElapsed = 0.0f;
		DestroyStack();
	}

	void SceneManager::DestroyStack()
	{
		// A region can start music in LevelLoader. Leaving the scenes stops that track.
		if (!m_stack.empty())
		{
			if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
				audio->StopMusic();
		}

		while (!m_stack.empty())
		{
			std::unique_ptr<Scene> scene = std::move(m_stack.back());
			m_stack.pop_back();
			if (scene != nullptr)
			{
				scene->OnUnload();
				scene.reset();
			}
		}
		m_currentLevel.clear();
	}

	void SceneManager::SwitchTo(const std::string& sceneName, bool isLevel)
	{
		// Persistent objects only move on to a next level, never to a plain scene such as the menu.
		Scene::PersistentObjects carried;
		if (isLevel)
			carried = TakePersistent();

		// Remove the old scenes before creating the new one. This also drops a background load.
		UnloadActiveScene();

		auto scene = m_factories.at(sceneName)();
		scene->m_name = sceneName;
		scene->m_sceneManager = this;
		m_currentLevel = isLevel ? sceneName : std::string();

		// Before OnLoad, so the new level can find the player and place it at its own start position.
		scene->AdoptPersistentObjects(std::move(carried));
		scene->OnLoad();
		m_stack.push_back(std::move(scene));
		Logger::Log("Scene loaded: " + sceneName);
		// Levels start their track from the level file. A scene such as the menu sets it in OnLoad.
		PlaySceneMusic(*m_stack.back());
	}

	void SceneManager::PushNow(const std::string& sceneName)
	{
		auto scene = m_factories.at(sceneName)();
		scene->m_name = sceneName;
		scene->m_sceneManager = this;
		scene->OnLoad();
		m_stack.push_back(std::move(scene));
		Logger::Log("Scene pushed: " + sceneName);
	}

	void SceneManager::PopNow()
	{
		if (m_stack.size() <= 1)
		{
			Logger::LogWarning("PopScene: there is no scene under the current one.");
			return;
		}

		std::unique_ptr<Scene> top = std::move(m_stack.back());
		m_stack.pop_back();
		if (top != nullptr)
		{
			top->OnUnload();
			top.reset();
		}
	}

	void SceneManager::BeginBackgroundLoad()
	{
		const auto factory = m_factories.find(m_pendingLevel);
		if (factory == m_factories.end() || !factory->second)
			return;

		auto scene = factory->second();
		scene->m_name = m_pendingLevel;
		scene->m_sceneManager = this;
		// The player has to be in the new scene before OnLoad. The old scene stays up behind the loading screen.
		scene->AdoptPersistentObjects(TakePersistent());

		auto holder = std::make_shared<std::unique_ptr<Scene>>(std::move(scene));
		std::promise<std::unique_ptr<Scene>> promise;
		m_backgroundLoad.future = promise.get_future();
		m_backgroundLoad.name = m_pendingLevel;
		m_backgroundLoad.active = true;
		m_backgroundLoad.thread = std::thread([holder, promise = std::move(promise)]() mutable {
			g_deferLevelMusic = true;
			try
			{
				if (*holder != nullptr)
					(*holder)->OnLoad();
				g_deferLevelMusic = false;
				promise.set_value(std::move(*holder));
			}
			catch (...)
			{
				g_deferLevelMusic = false;
				try
				{
					if (*holder != nullptr)
						(*holder)->OnUnload();
				}
				catch (...)
				{
				}
				promise.set_exception(std::current_exception());
			}
		});
	}

	void SceneManager::AbandonBackgroundLoad(bool keepPersistent)
	{
		if (m_backgroundLoad.thread.joinable())
		{
			std::unique_ptr<Scene> scene;
			try
			{
				scene = m_backgroundLoad.future.get();
			}
			catch (const std::exception& exception)
			{
				Logger::LogError(std::string("Scene load failed: ") + exception.what());
			}
			m_backgroundLoad.thread.join();
			m_backgroundLoad.active = false;
			m_backgroundLoad.name.clear();

			if (scene != nullptr)
			{
				if (keepPersistent)
					AppendPersistent(m_carriedAside, scene->ExtractPersistentObjects());
				scene->OnUnload();
				scene.reset();
			}
		}
		else
		{
			m_backgroundLoad.active = false;
		}

		if (!keepPersistent)
			DropCarriedAside();
	}

	void SceneManager::InstallLoadedScene(std::unique_ptr<Scene> scene, const std::string& sceneName)
	{
		DestroyStack();
		m_currentLevel = sceneName;
		Scene* installed = scene.get();
		m_stack.push_back(std::move(scene));
		// OnLoad ran on the background thread and did not start audio. Start it here, on the main thread.
		PlaySceneMusic(*installed);
		Logger::Log("Scene loaded: " + sceneName);
	}

	void SceneManager::DropCarriedAside()
	{
		if (m_carriedAside.objects.empty())
		{
			m_carriedAside.mainCamera = nullptr;
			return;
		}

		// A temporary scene so the objects get OnDestroy, the same as when a scene is unloaded.
		Scene bin;
		bin.AdoptPersistentObjects(std::move(m_carriedAside));
		bin.OnUnload();
	}

	void SceneManager::PlaySceneMusic(const Scene& scene) const
	{
		IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>();
		if (audio == nullptr)
			return;

		if (scene.GetMusic().empty())
			audio->StopMusic();
		else
			audio->PlayMusic(scene.GetMusic(), scene.GetMusicVolume());
	}

	void SceneManager::RenderLoadingScreen() const
	{
		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		const Point windowSize = renderer->GetWindowSize();
		renderer->SetScreenView();
		renderer->DrawRect({ 0.0f, 0.0f }, windowSize, Color{ 0.04f, 0.05f, 0.09f, 1.0f });

		DrawLoadingLabel(renderer, LoadingMessage(m_pendingLevel), { windowSize.x * 0.5f, windowSize.y * 0.5f - 54.0f });

		// Dots that travel in a circle for as long as the screen is up, including while the next scene loads.
		const Point orbit{ windowSize.x * 0.5f, windowSize.y * 0.5f - 8.0f };
		constexpr float radius = 26.0f;
		const float spin = m_loadingElapsed * 5.0f;
		for (int dot = 0; dot < LoadingDotCount; ++dot)
		{
			const float angle = spin + static_cast<float>(dot) * 6.2831853f / static_cast<float>(LoadingDotCount);
			const float shade = 0.35f + 0.65f * (static_cast<float>(dot) / static_cast<float>(LoadingDotCount - 1));
			renderer->DrawRect({ orbit.x + std::cos(angle) * radius, orbit.y + std::sin(angle) * radius },
				{ 8.0f, 8.0f }, Color{ shade, shade, shade, 1.0f });
		}

		// A bar that fills up while the loading screen is visible.
		const float barWidth = windowSize.x * 0.4f;
		const Point barPosition{ (windowSize.x - barWidth) * 0.5f, windowSize.y * 0.5f + 36.0f };
		const float progress =
			m_loadingScreenSeconds > 0.0f ? std::min(m_loadingElapsed / m_loadingScreenSeconds, 1.0f) : 1.0f;
		renderer->DrawRect(barPosition, { barWidth, 8.0f }, Color{ 0.20f, 0.22f, 0.30f, 1.0f });
		renderer->DrawRect(barPosition, { barWidth * progress, 8.0f }, Color{ 0.90f, 0.92f, 1.0f, 1.0f });
	}

	Scene::PersistentObjects SceneManager::TakePersistent()
	{
		Scene::PersistentObjects carried = std::move(m_carriedAside);
		m_carriedAside = {};
		for (auto& scene : m_stack)
			AppendPersistent(carried, scene->ExtractPersistentObjects());
		return carried;
	}

	std::size_t SceneManager::FindLevelIndex(const std::string& levelName) const
	{
		const auto found = std::find(m_levelOrder.begin(), m_levelOrder.end(), levelName);
		return static_cast<std::size_t>(found - m_levelOrder.begin()); // m_levelOrder.size() when not found
	}

} // namespace engine
