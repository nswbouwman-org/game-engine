#pragma once

#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "engine/components/Component.h"
#include "engine/world/Transform.h"

namespace engine
{

	class Scene;

	// An object in the world. Always has a Transform and can have components and children.
	//
	// Do not create a GameObject yourself with new or make_unique; use the scene instead:
	//     GameObject* player = scene.CreateGameObject("Player");
	// The scene owns it and cleans the object up.
	class GameObject
	{
		public:
			GameObject() = default;
			virtual ~GameObject() = default; // virtual: Camera and UIObject inherit from this

			GameObject(const GameObject&) = delete;
			GameObject& operator=(const GameObject&) = delete;

			std::string name;
			std::string tag;
			bool active = true;

			// Stays alive when the next level starts (US07), like DontDestroyOnLoad in Unity.
			// Its children go along. Use it for the player:
			//     player->persistent = true;
			bool persistent = false;

			// Components. The GameObject owns its components.
			template <typename T, typename... Args>
			T* AddComponent(Args&&... args);

			template <typename T>
			T* GetComponent() const;

			// The component is cleaned up at the end of the frame (US05 Medium).
			template <typename T>
			void RemoveComponent();

			Transform& GetTransform();
			const Transform& GetTransform() const;
			Point GetWorldPosition() const;

			// Hierarchy. A child moves with its parent.
			void SetParent(GameObject* newParent);
			GameObject* GetParent() const;
			const std::vector<GameObject*>& GetChildren() const;

			// Active when this object and all its parents are active.
			bool IsActiveInWorld() const;
			Scene* GetScene() const;

		protected:
			// For subclasses that update themselves, such as Button (US08). Called after the components.
			virtual void UpdateSelf(float /*deltaTime*/) {}

			// For subclasses that draw themselves, such as Text (US08). Called after the components.
			virtual void RenderSelf() {}

		private:
			friend class Scene; // only the scene calls Update/Render and cleans up

			void Update(float deltaTime);
			void Render();
			void RemoveMarkedComponents();
			void DestroyAllComponents();

			Transform m_transform;
			std::vector<std::unique_ptr<Component>> m_components;
			GameObject* m_parent = nullptr;
			std::vector<GameObject*> m_children; // not an owner: the scene owns all objects
			Scene* m_scene = nullptr;
			bool m_isMarkedForDestroy = false;
	};

	// Templates must live in the header, otherwise the compiler cannot instantiate them.

	template <typename T, typename... Args>
	T* GameObject::AddComponent(Args&&... args)
	{
		static_assert(std::is_base_of_v<Component, T>, "AddComponent<T>: T must derive from Component");

		auto component = std::make_unique<T>(std::forward<Args>(args)...);
		T* result = component.get();
		result->m_gameObject = this;
		m_components.push_back(std::move(component));
		return result;
	}

	template <typename T>
	T* GameObject::GetComponent() const
	{
		static_assert(std::is_base_of_v<Component, T>, "GetComponent<T>: T must derive from Component");

		for (const auto& component : m_components)
		{
			if (component->m_isMarkedForRemoval)
				continue;
			if (T* result = dynamic_cast<T*>(component.get()))
				return result;
		}
		return nullptr;
	}

	template <typename T>
	void GameObject::RemoveComponent()
	{
		if (T* component = GetComponent<T>())
			component->m_isMarkedForRemoval = true;
	}

} // namespace engine
