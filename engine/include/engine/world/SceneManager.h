#pragma once

#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <unordered_map>

#include "engine/world/Scene.h"

namespace engine
{

	// Houdt bij welke scenes er zijn en welke actief is.
	//
	//     scenes.RegisterScene<MenuScene>("Menu");
	//     scenes.LoadScene("Menu");
	//
	// Een wissel gebeurt aan het einde van de frame, zodat de lopende frame netjes afloopt.
	class SceneManager
	{
		public:
			using SceneFactory = std::function<std::unique_ptr<Scene>()>;

			template <typename T>
			void RegisterScene(const std::string& sceneName);
			void RegisterScene(const std::string& sceneName, SceneFactory factory);

			// Geeft false en een foutmelding bij een onbekende naam. De huidige scene blijft dan actief.
			bool LoadScene(const std::string& sceneName);
			Scene* GetActiveScene() const;

			// TODO(US07): LoadLevel, ReloadLevel en UnloadLevel.
			// TODO(US02 Maximum): scenes bovenop elkaar, zoals een pauzemenu over Gameplay.

		private:
			friend class Engine; // alleen de Engine roept deze functies aan in de game loop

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
		static_assert(std::is_base_of_v<Scene, T>, "RegisterScene<T>: T moet van Scene erven");
		RegisterScene(sceneName, [] { return std::make_unique<T>(); });
	}

} // namespace engine
