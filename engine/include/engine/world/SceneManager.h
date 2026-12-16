#pragma once

#include <cstddef>
#include <functional>
#include <future>
#include <memory>
#include <string>
#include <thread>
#include <type_traits>
#include <unordered_map>
#include <vector>

#include "engine/world/Scene.h"

namespace engine
{

	// Keeps track of which scenes exist and which ones are loaded.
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
	// A level switch shows a loading screen first. The next scene is built on a background thread while that
	// screen keeps moving (US02). GameObjects with `persistent = true` move on to the next level.
	//
	// Scenes can also be stacked (US02). PushScene loads one on top of the current scene, without unloading it,
	// for example a pause menu over the level. PopScene removes only the top scene.
	class SceneManager
	{
		public:
			using SceneFactory = std::function<std::unique_ptr<Scene>()>;

			SceneManager() = default;
			~SceneManager();

			SceneManager(const SceneManager&) = delete;
			SceneManager& operator=(const SceneManager&) = delete;

			template <typename T>
			void RegisterScene(const std::string& sceneName);
			void RegisterScene(const std::string& sceneName, SceneFactory factory);

			// Returns false and an error message for an unknown name. The current scene stays active.
			// Use this for scenes such as the menu: it replaces the whole stack and cleans up everything,
			// persistent objects included.
			bool LoadScene(const std::string& sceneName);

			// The scene on top. This is the one that updates. Null when nothing is loaded.
			Scene* GetActiveScene() const;

			// The scene at the bottom of the stack, for example the level under a pause menu.
			Scene* GetBaseScene() const;

			// How many scenes are loaded on top of each other. 0 when nothing is loaded.
			std::size_t GetSceneCount() const;

			// Loads a scene on top of the current one. The scenes below stay loaded and stop updating.
			// Returns false for an unknown name. The stack stays as it is.
			bool PushScene(const std::string& sceneName);

			// Removes the top scene and resumes the one below. Returns false when nothing is stacked underneath.
			bool PopScene();

			// Levels (US07). A level is a scene, so it can also be found by LoadScene, but only LoadLevel
			// shows the loading screen, keeps track of the current level and carries persistent objects along.
			template <typename T>
			void RegisterLevel(const std::string& levelName);
			void RegisterLevel(const std::string& levelName, SceneFactory factory);

			// Returns false and an error message for an unknown level. The current level stays active.
			// The very first level loads at once; every later switch shows the loading screen first and builds
			// the level on a background thread.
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
			const std::vector<std::string>& GetLevelOrder() const;

			// US105: drop level factories and order so a LevelRegistry can rebind them.
			// Does not unload the active scene.
			void ClearLevelRegistrations();

			// The loading screen stays at least this long, so it can be seen even if a level loads fast.
			void SetLoadingScreenDuration(float seconds);
			bool IsLoadingScreenVisible() const;

			// TODO(US07 Maximum): regions that load and unload by the position of the player, without loading screen.

		private:
			friend class Engine;                 // only Engine calls these functions in the game loop
			friend class SceneManagerTestAccess; // unit tests run a frame without Engine (tests/src/mocks)

			// A level that is being built off the main thread while the loading screen animates.
			struct BackgroundLoad
			{
					std::string name;
					std::future<std::unique_ptr<Scene>> future;
					std::thread thread;
					bool active = false;
			};

			void Update(float deltaTime);
			void Render();
			void EndFrame(float unscaledDeltaTime);
			void UnloadActiveScene();
			void DestroyStack();
			void SwitchTo(const std::string& sceneName, bool isLevel);
			void PushNow(const std::string& sceneName);
			void PopNow();
			void BeginBackgroundLoad();
			void AbandonBackgroundLoad(bool keepPersistent);
			void InstallLoadedScene(std::unique_ptr<Scene> scene, const std::string& sceneName);
			void DropCarriedAside();
			void PlaySceneMusic(const Scene& scene) const;
			void RenderLoadingScreen() const;
			static void AppendPersistent(Scene::PersistentObjects& carried, Scene::PersistentObjects part);
			Scene::PersistentObjects TakePersistent();
			std::size_t FindLevelIndex(const std::string& levelName) const;

			std::unordered_map<std::string, SceneFactory> m_factories;
			std::vector<std::unique_ptr<Scene>> m_stack; // bottom to top; the back is the active scene
			std::string m_pendingScene;
			std::string m_pendingPush;
			bool m_pendingPop = false;
			// True while the scene that just arrived is given its first update. A press that caused the
			// switch is still "this frame", so that update cannot switch again and does not see the click.
			bool m_catchingUp = false;

			std::vector<std::string> m_levelOrder; // the order of RegisterLevel
			std::string m_currentLevel;
			std::string m_pendingLevel; // not empty while the loading screen is visible
			bool m_hasPendingUnload = false;
			bool m_hasDrawnLoadingScreen = false; // the old level is only removed after the screen was drawn once
			float m_loadingScreenSeconds = 0.5f;
			float m_loadingElapsed = 0.0f;
			BackgroundLoad m_backgroundLoad;
			Scene::PersistentObjects m_carriedAside; // persistent objects waiting between two background loads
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
