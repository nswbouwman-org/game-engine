#include "engine/world/SceneManager.h"

#include "engine/core/Logger.h"

namespace engine
{

	void SceneManager::RegisterScene(const std::string& sceneName, SceneFactory factory)
	{
		if (!factory)
		{
			Logger::LogError("RegisterScene: geen factory voor scene '" + sceneName + "'");
			return;
		}
		m_factories[sceneName] = std::move(factory);
	}

	bool SceneManager::LoadScene(const std::string& sceneName)
	{
		if (!m_factories.contains(sceneName))
		{
			Logger::LogError("Onbekende scene '" + sceneName + "'. De huidige scene blijft actief.");
			return false;
		}

		// De eerste scene laden we meteen. Een wissel gebeurt aan het einde van de frame.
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

		m_activeScene->OnUnload();
		m_activeScene.reset(); // de scene ruimt al zijn GameObjects op
	}

	void SceneManager::SwitchTo(const std::string& sceneName)
	{
		// Eerst de oude scene weg, dan pas de nieuwe maken: zo staan ze nooit samen in het geheugen.
		UnloadActiveScene();

		m_activeScene = m_factories.at(sceneName)();
		m_activeScene->m_name = sceneName;
		m_activeScene->m_sceneManager = this;
		m_activeScene->OnLoad();
		Logger::Log("Scene geladen: " + sceneName);
	}

} // namespace engine
