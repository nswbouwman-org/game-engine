#include "engine/world/SceneManager.h"

#include <algorithm>
#include <utility>

#include "engine/core/Color.h"
#include "engine/core/Logger.h"
#include "engine/core/Point.h"
#include "facades/IAudioFacade.h"
#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		constexpr const char* LoadingFontPath = "assets/fonts/arial.ttf";
		constexpr unsigned LoadingFontSize = 32;

	} // namespace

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
		if (!m_factories.contains(sceneName))
		{
			Logger::LogError("Unknown scene '" + sceneName + "'. The current scene stays active.");
			return false;
		}

		// The last request wins: a scene replaces a level that is still waiting behind the loading screen.
		m_pendingLevel.clear();
		m_hasPendingUnload = false;

		// Load the first scene immediately; a switch happens at end of frame.
		if (m_activeScene == nullptr)
			SwitchTo(sceneName, false);
		else
			m_pendingScene = sceneName;
		return true;
	}

	Scene* SceneManager::GetActiveScene() const
	{
		return m_activeScene.get();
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
		if (FindLevelIndex(levelName) == m_levelOrder.size())
		{
			Logger::LogError("Unknown level '" + levelName + "'. The current level stays active.");
			return false;
		}

		m_pendingScene.clear();
		m_hasPendingUnload = false;

		// Nothing to hide behind a loading screen yet, so the first level loads at once.
		if (m_activeScene == nullptr)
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
		if (m_currentLevel.empty())
		{
			Logger::LogWarning("UnloadLevel: no level is loaded.");
			return;
		}

		// At the end of the frame, so the script that asks for it can finish its frame.
		m_pendingScene.clear();
		m_pendingLevel.clear();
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
		// The level stands still behind the loading screen.
		if (m_activeScene != nullptr && m_pendingLevel.empty())
			m_activeScene->Update(deltaTime);
	}

	void SceneManager::Render()
	{
		if (!m_pendingLevel.empty())
		{
			RenderLoadingScreen();
			m_hasDrawnLoadingScreen = true;
			return;
		}

		if (m_activeScene != nullptr)
			m_activeScene->Render();
	}

	void SceneManager::EndFrame(float unscaledDeltaTime)
	{
		if (m_activeScene != nullptr)
			m_activeScene->RemoveDestroyedObjects();

		if (m_hasPendingUnload)
		{
			m_hasPendingUnload = false;
			UnloadActiveScene();
		}

		if (!m_pendingScene.empty())
		{
			const std::string next = m_pendingScene;
			m_pendingScene.clear();
			SwitchTo(next, false);
		}

		if (!m_pendingLevel.empty())
		{
			// Real time, so pausing or slow motion (US06) does not change how long the screen stays.
			m_loadingElapsed += unscaledDeltaTime;

			// The old level only goes after the loading screen was drawn once and was visible long enough.
			if (m_hasDrawnLoadingScreen && m_loadingElapsed >= m_loadingScreenSeconds)
			{
				const std::string next = m_pendingLevel;
				m_pendingLevel.clear();
				SwitchTo(next, true);
			}
		}
	}

	void SceneManager::UnloadActiveScene()
	{
		m_pendingScene.clear();
		m_pendingLevel.clear();
		m_currentLevel.clear();
		if (m_activeScene == nullptr)
			return;

		// A region can start music in LevelLoader. Leaving the scene stops that track.
		if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
			audio->StopMusic();

		m_activeScene->OnUnload();
		m_activeScene.reset(); // the scene already cleans up its GameObjects
	}

	void SceneManager::SwitchTo(const std::string& sceneName, bool isLevel)
	{
		// Persistent objects only move on to a next level, never to a plain scene such as the menu.
		Scene::PersistentObjects carried;
		if (isLevel && m_activeScene != nullptr)
			carried = m_activeScene->ExtractPersistentObjects();

		// Remove the old scene before creating the new one so they never coexist in memory.
		UnloadActiveScene();

		m_activeScene = m_factories.at(sceneName)();
		m_activeScene->m_name = sceneName;
		m_activeScene->m_sceneManager = this;
		m_currentLevel = isLevel ? sceneName : std::string();

		// Before OnLoad, so the new level can find the player and place it at its own start position.
		m_activeScene->AdoptPersistentObjects(std::move(carried));
		m_activeScene->OnLoad();
		Logger::Log("Scene loaded: " + sceneName);
	}

	void SceneManager::RenderLoadingScreen() const
	{
		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		const Point windowSize = renderer->GetWindowSize();
		renderer->SetScreenView();
		renderer->DrawRect({ 0.0f, 0.0f }, windowSize, Color{ 0.04f, 0.05f, 0.09f, 1.0f });

		const std::string message = "Loading " + m_pendingLevel + "...";
		const float textWidth = renderer->MeasureTextWidth(message, LoadingFontPath, LoadingFontSize);
		renderer->DrawText(message, LoadingFontPath, LoadingFontSize,
			{ (windowSize.x - textWidth) * 0.5f, windowSize.y * 0.5f - 40.0f }, Color{ 1.0f, 1.0f, 1.0f, 1.0f });

		// A bar that fills up while the loading screen is visible.
		const float barWidth = windowSize.x * 0.4f;
		const Point barPosition{ (windowSize.x - barWidth) * 0.5f, windowSize.y * 0.5f + 10.0f };
		const float progress =
			m_loadingScreenSeconds > 0.0f ? std::min(m_loadingElapsed / m_loadingScreenSeconds, 1.0f) : 1.0f;
		renderer->DrawRect(barPosition, { barWidth, 8.0f }, Color{ 0.20f, 0.22f, 0.30f, 1.0f });
		renderer->DrawRect(barPosition, { barWidth * progress, 8.0f }, Color{ 0.90f, 0.92f, 1.0f, 1.0f });
	}

	std::size_t SceneManager::FindLevelIndex(const std::string& levelName) const
	{
		const auto found = std::find(m_levelOrder.begin(), m_levelOrder.end(), levelName);
		return static_cast<std::size_t>(found - m_levelOrder.begin()); // m_levelOrder.size() when not found
	}

} // namespace engine
