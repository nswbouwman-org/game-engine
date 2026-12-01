#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>

#include "engine/world/Scene.h"

namespace engine
{

	// Keeps track of which scenes exist and which one is active.
	//
	//     scenes.RegisterScene<MenuScene>("Menu");
	//     scenes.LoadScene("Menu");
	//
	// Levels (US07) are scenes in an ordered list. Register them in the order you play them:
	//
	//     scenes.RegisterLevel<Level1Scene>("Level1");
	//     scenes.RegisterLevel<Level2Scene>("Level2");
	//     scenes.LoadLevel("Level1");
	//     scenes.LoadNextLevel(); // Level2
	//
	// A switch happens at the end of the frame so the running frame finishes cleanly.
	// A level switch shows a loading screen first. GameObjects with `persistent = true` move on to the next level.
	class SceneManager
	{
		public:
			using SceneFactory = std::function<std::unique_ptr<Scene>()>;

			template <typename T>
			void RegisterScene(const std::string& sceneName);
			void RegisterScene(const std::string& sceneName, SceneFactory factory);

			// Returns false and an error message for an unknown name. The current scene stays active.
			// Use this for scenes such as the menu: it cleans up everything, persistent objects included.
			bool LoadScene(const std::string& sceneName);
			Scene* GetActiveScene() const;

			// Levels (US07). A level is a scene, so it can also be found by LoadScene, but only LoadLevel
			// shows the loading screen, keeps track of the current level and carries persistent objects along.
			template <typename T>
			void RegisterLevel(const std::string& levelName);
			void RegisterLevel(const std::string& levelName, SceneFactory factory);

			// Returns false and an error message for an unknown level. The current level stays active.
			// The very first level loads at once; every later switch shows the loading screen first.
			bool LoadLevel(const std::string& levelName);

			// The level after the current one in the order of RegisterLevel.
			// Returns false (and nothing happens) at the last level or when no level is loaded.
			bool LoadNextLevel();

			// Starts the current level over: all its objects are replaced by new ones.
			bool ReloadLevel();

			// Removes the current level and all its objects, persistent objects included.
			void UnloadLevel();

			const std::string& GetCurrentLevelName() const; // empty when no level is loaded
			std::size_t GetLevelCount() const;
			bool HasNextLevel() const;

			// The loading screen stays at least this long, so it can be seen even if a level loads fast.
			void SetLoadingScreenDuration(float seconds);
			bool IsLoadingScreenVisible() const;

			// TODO(US07 Maximum): regions that load and unload by the position of the player, without loading screen.
			// TODO(US02 Maximum): scenes stacked on top of each other, such as a pause menu over Gameplay.

		private:
			friend class Engine;                 // only Engine calls these functions in the game loop
			friend class SceneManagerTestAccess; // unit tests run a frame without Engine (tests/src/mocks)

			void Update(float deltaTime);
			void Render();
			void EndFrame(float unscaledDeltaTime);
			void UnloadActiveScene();
			void SwitchTo(const std::string& sceneName, bool isLevel);
			void RenderLoadingScreen() const;
			std::size_t FindLevelIndex(const std::string& levelName) const;

			std::unordered_map<std::string, SceneFactory> m_factories;
			std::unique_ptr<Scene> m_activeScene;
			std::string m_pendingScene;

			std::vector<std::string> m_levelOrder; // the order of RegisterLevel
			std::string m_currentLevel;
			std::string m_pendingLevel; // not empty while the loading screen is visible
			bool m_hasPendingUnload = false;
			bool m_hasDrawnLoadingScreen = false; // the old level is only removed after the screen was drawn once
			float m_loadingScreenSeconds = 0.5f;
			float m_loadingElapsed = 0.0f;
	};

	template <typename T>
	void SceneManager::RegisterScene(const std::string& sceneName)
	{
		static_assert(std::is_base_of_v<Scene, T>, "RegisterScene<T>: T must derive from Scene");
		RegisterScene(sceneName, [] { return std::make_unique<T>(); });
	}

	template <typename T>
	void SceneManager::RegisterLevel(const std::string& levelName)
	{
		static_assert(std::is_base_of_v<Scene, T>, "RegisterLevel<T>: T must derive from Scene");
		RegisterLevel(levelName, [] { return std::make_unique<T>(); });
	}

} // namespace engine
