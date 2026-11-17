#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

#include "engine/world/GameObject.h"

namespace engine
{

	class Camera;
	class SceneManager;

	// Een scene bevat GameObjects, zoals het menu of een level.
	// Maak een eigen scene door hiervan te erven en OnLoad te overschrijven:
	//
	//     class MenuScene : public engine::Scene
	//     {
	//     public:
	//         void OnLoad() override { CreateGameObject("Logo"); }
	//     };
	//
	// De scene is eigenaar van al zijn GameObjects (ook de children).
	class Scene
	{
		public:
			Scene() = default;
			virtual ~Scene();

			Scene(const Scene&) = delete;
			Scene& operator=(const Scene&) = delete;

			// Levenscyclus (US02). OnLoad vult de scene, OnUnload ruimt eigen dingen op.
			virtual void OnLoad() {}
			virtual void OnUnload() {}

			// Maakt een GameObject (of een subklasse zoals Camera) in deze scene.
			// Objecten die tijdens een frame worden gemaakt, doen vanaf de volgende frame mee.
			template <typename T = GameObject>
			T* CreateGameObject(const std::string& objectName);

			// Markeert het object en zijn children. Ze worden aan het einde van de frame opgeruimd.
			void Destroy(GameObject* object);

			GameObject* FindByName(const std::string& objectName) const;
			GameObject* FindByTag(const std::string& objectTag) const;

			void SetMainCamera(Camera* camera);
			Camera* GetMainCamera() const;

			const std::string& GetName() const;
			SceneManager* GetSceneManager() const;
			std::size_t GetObjectCount() const;

		private:
			friend class SceneManager; // alleen de SceneManager laadt, update en tekent scenes

			GameObject* AddGameObject(std::unique_ptr<GameObject> object);
			void Update(float deltaTime);
			void Render();
			void RemoveDestroyedObjects();

			std::string m_name;
			SceneManager* m_sceneManager = nullptr;
			std::vector<std::unique_ptr<GameObject>> m_objects;
			Camera* m_mainCamera = nullptr;
	};

	template <typename T>
	T* Scene::CreateGameObject(const std::string& objectName)
	{
		static_assert(std::is_base_of_v<GameObject, T>, "CreateGameObject<T>: T moet van GameObject erven");

		auto object = std::make_unique<T>();
		object->name = objectName;
		return static_cast<T*>(AddGameObject(std::move(object)));
	}

} // namespace engine
