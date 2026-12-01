#include "engine/world/SceneManager.h"

#include "engine/core/Logger.h"
#include "facades/IAudioFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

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

		// Load the first scene immediately; a switch happens at end of frame.
		if (m_activeScene == nullptr)
			SwitchTo(sceneName);
		else
			m_pendingScene = sceneName;
		return true;
	}

	Scene* SceneManager::GetActiveScene() const
	{
		return m_activeScene.get();
	}

	void SceneManager::Update(float deltaTime)
	{
		if (m_activeScene != nullptr)
			m_activeScene->Update(deltaTime);
	}

	void SceneManager::Render()
	{
		if (m_activeScene != nullptr)
			m_activeScene->Render();
	}

	void SceneManager::EndFrame()
	{
		if (m_activeScene != nullptr)
			m_activeScene->RemoveDestroyedObjects();

		if (!m_pendingScene.empty())
		{
			const std::string next = m_pendingScene;
			m_pendingScene.clear();
			SwitchTo(next);
		}
	}

	void SceneManager::UnloadActiveScene()
	{
		m_pendingScene.clear();
		if (m_activeScene == nullptr)
			return;

		// A region can start music in LevelLoader. Leaving the scene stops that track.
		if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
			audio->StopMusic();

		m_activeScene->OnUnload();
		m_activeScene.reset(); // the scene already cleans up its GameObjects
	}

	void SceneManager::SwitchTo(const std::string& sceneName)
	{
		// Remove the old scene before creating the new one so they never coexist in memory.
		UnloadActiveScene();

		m_activeScene = m_factories.at(sceneName)();
		m_activeScene->m_name = sceneName;
		m_activeScene->m_sceneManager = this;
		m_activeScene->OnLoad();
		Logger::Log("Scene loaded: " + sceneName);
	}

} // namespace engine