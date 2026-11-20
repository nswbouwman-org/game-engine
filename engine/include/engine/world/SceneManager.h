#pragma once

#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <unordered_map>

#include "engine/world/Scene.h"

namespace engine
{

	// Keeps track of which scenes exist and which one is active.
	//
	//     scenes.RegisterScene<MenuScene>("Menu");
	//     scenes.LoadScene("Menu");
	//
	// A switch happens at the end of the frame so the running frame finishes cleanly.
	class SceneManager
	{
		public:
			using SceneFactory = std::function<std::unique_ptr<Scene>()>;

			template <typename T>
			void RegisterScene(const std::string& sceneName);
			void RegisterScene(const std::string& sceneName, SceneFactory factory);

			// Returns false and an error message for an unknown name. The current scene stays active.
			bool LoadScene(const std::string& sceneName);
			Scene* GetActiveScene() const;

			// TODO(US07): LoadLevel, ReloadLevel and UnloadLevel.
			// TODO(US02 Maximum): scenes stacked on top of each other, such as a pause menu over Gameplay.

		private:
			friend class Engine; // only Engine calls these functions in the game loop

			void Update(float deltaTime);
			void Render();
			void EndFrame();
			void UnloadActiveScene();
			void SwitchTo(const std::string& sceneName);

			std::unordered_map<std::string, SceneFactory> m_factories;
			std::unique_ptr<Scene> m_activeScene;
			std::string m_pendingScene;
	};

	template <typename T>
	void SceneManager::RegisterScene(const std::string& sceneName)
	{
		static_assert(std::is_base_of_v<Scene, T>, "RegisterScene<T>: T must derive from Scene");
		RegisterScene(sceneName, [] { return std::make_unique<T>(); });
	}

} // namespace engine