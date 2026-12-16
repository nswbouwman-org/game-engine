#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

#include "engine/core/Color.h"
#include "engine/level/SpawnPoint.h"
#include "engine/world/GameObject.h"

namespace engine
{

	class Camera;
	class SceneManager;

	// A scene contains GameObjects, such as the menu or a level.
	// Create your own scene by inheriting from this and overriding OnLoad:
	//
	//     class MenuScene : public engine::Scene
	//     {
	//     public:
	//         void OnLoad() override { CreateGameObject("Logo"); }
	//     };
	//
	// The scene owns all its GameObjects (including children).
	class Scene
	{
		public:
			Scene() = default;
			virtual ~Scene();

			Scene(const Scene&) = delete;
			Scene& operator=(const Scene&) = delete;

			// Lifecycle (US02), in this order:
			// OnLoad fills the scene, OnStart runs once before the first frame,
			// OnUpdate runs every frame while this scene is on top, OnUnload cleans up your own resources.
			virtual void OnLoad() {}
			virtual void OnStart() {}
			virtual void OnUpdate(float /*deltaTime*/) {}
			virtual void OnUnload() {}

			// Creates a GameObject (or a subclass such as Camera) in this scene.
			// Objects created during a frame participate from the next frame onward.
			template <typename T = GameObject>
			T* CreateGameObject(const std::string& objectName);

			// Marks the object and its children. They are cleaned up at the end of the frame.
			void Destroy(GameObject* object);

			GameObject* FindByName(const std::string& objectName) const;
			GameObject* FindByTag(const std::string& objectTag) const;

			void SetMainCamera(Camera* camera);
			Camera* GetMainCamera() const;

			const std::string& GetName() const;
			SceneManager* GetSceneManager() const;
			std::size_t GetObjectCount() const;
			//Objects that are active in the world (own flag and all parents) and not destroyed this frame (US04).
			std::size_t GetActiveObjectCount() const;

			// Level file data (US01). LevelLoader fills this when a region is loaded or saved.
			void SetLevelName(const std::string& levelName);
			const std::string& GetLevelName() const;
			void SetLevelPath(const std::string& levelPath);
			const std::string& GetLevelPath() const;
			void SetLevelVersion(int version);
			int GetLevelVersion() const;
			void SetBackground(const Color& color);
			const Color& GetBackground() const;
			void SetMusic(const std::string& musicPath);
			const std::string& GetMusic() const;
			// 0 is silent, 1 is full. The menu uses this; levels stay at 1.
			void SetMusicVolume(float volume);
			float GetMusicVolume() const;
			void ClearSpawnPoints();
			void AddSpawnPoint(SpawnPoint spawn);
			const SpawnPoint* FindSpawnPoint(const std::string& spawnName) const;
			const std::vector<SpawnPoint>& GetSpawnPoints() const;

			// Every object in the scene, including children. Skips objects marked for destroy.
			template <typename Visitor>
			void ForEachGameObject(Visitor&& visitor);

			template <typename Visitor>
			void ForEachGameObject(Visitor&& visitor) const;

		private:
			friend class SceneManager;    // only SceneManager loads, updates and renders scenes
			friend class SceneTestAccess; // unit tests run a frame without Engine (tests/src/mocks)

			// The objects that move on to the next level (US07): everything with GameObject::persistent,
			// plus their children, and the main camera if it is one of them.
			struct PersistentObjects
			{
					std::vector<std::unique_ptr<GameObject>> objects;
					Camera* mainCamera = nullptr;
			};

			GameObject* AddGameObject(std::unique_ptr<GameObject> object);
			void Update(float deltaTime);
			void Render();
			void RemoveDestroyedObjects();

			// US07: takes the persistent objects out of this scene, and puts them in the next one.
			PersistentObjects ExtractPersistentObjects();
			void AdoptPersistentObjects(PersistentObjects carried);

			std::string m_name;
			SceneManager* m_sceneManager = nullptr;
			bool m_hasStarted = false;
			std::vector<std::unique_ptr<GameObject>> m_objects;
			Camera* m_mainCamera = nullptr;

			int m_levelVersion = 0;
			Color m_background{ 0.20f, 0.36f, 0.22f, 1.0f };
			std::string m_levelName;
			std::string m_levelPath;
			std::string m_music;
			float m_musicVolume = 1.0f;
			std::vector<SpawnPoint> m_spawnPoints;
	};

	template <typename T>
	T* Scene::CreateGameObject(const std::string& objectName)
	{
		static_assert(std::is_base_of_v<GameObject, T>, "CreateGameObject<T>: T must derive from GameObject");

		auto object = std::make_unique<T>();
		object->name = objectName;
		return static_cast<T*>(AddGameObject(std::move(object)));
	}

	template <typename Visitor>
	void Scene::ForEachGameObject(Visitor&& visitor)
	{
		for (const auto& object : m_objects)
		{
			if (!object->m_isMarkedForDestroy)
				visitor(*object);
		}
	}

	template <typename Visitor>
	void Scene::ForEachGameObject(Visitor&& visitor) const
	{
		for (const auto& object : m_objects)
		{
			if (!object->m_isMarkedForDestroy)
				visitor(static_cast<const GameObject&>(*object));
		}
	}

} // namespace engine
