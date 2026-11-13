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

	// Een object in de wereld. Heeft altijd een Transform en kan componenten en kinderen hebben.
	//
	// Maak een GameObject niet zelf aan met new of make_unique, maar via de scene:
	//     GameObject* player = scene.CreateGameObject("Player");
	// De scene is eigenaar en ruimt het object op.
	class GameObject
	{
		public:
			GameObject() = default;
			virtual ~GameObject() = default; // virtual: Camera en UIObject erven hiervan

			GameObject(const GameObject&) = delete;
			GameObject& operator=(const GameObject&) = delete;

			std::string name;
			std::string tag;
			bool active = true;

			// Componenten. Het GameObject is eigenaar van zijn componenten.
			template <typename T, typename... Args>
			T* AddComponent(Args&&... args);

			template <typename T>
			T* GetComponent() const;

			// Het component wordt aan het einde van de frame opgeruimd (US05 Medium).
			template <typename T>
			void RemoveComponent();

			Transform& GetTransform();
			const Transform& GetTransform() const;
			Point GetWorldPosition() const;

			// Hiërarchie. Een child beweegt mee met zijn parent.
			void SetParent(GameObject* newParent);
			GameObject* GetParent() const;
			const std::vector<GameObject*>& GetChildren() const;

			// Actief als dit object én al zijn parents actief zijn.
			bool IsActiveInWorld() const;
			Scene* GetScene() const;

		protected:
			// Voor subklassen die zelf iets tekenen, zoals Text (US08). Wordt na de componenten aangeroepen.
			virtual void RenderSelf() {}

		private:
			friend class Scene; // alleen de scene roept Update/Render aan en ruimt op

			void Update(float deltaTime);
			void Render();
			void RemoveMarkedComponents();
			void DestroyAllComponents();

			Transform m_transform;
			std::vector<std::unique_ptr<Component>> m_components;
			GameObject* m_parent = nullptr;
			std::vector<GameObject*> m_children; // geen eigenaar: de scene is eigenaar van alle objecten
			Scene* m_scene = nullptr;
			bool m_isMarkedForDestroy = false;
	};

	// Templates moeten in de header staan, anders kan de compiler ze niet invullen.

	template <typename T, typename... Args>
	T* GameObject::AddComponent(Args&&... args)
	{
		static_assert(std::is_base_of_v<Component, T>, "AddComponent<T>: T moet van Component erven");

		auto component = std::make_unique<T>(std::forward<Args>(args)...);
		T* result = component.get();
		result->m_gameObject = this;
		m_components.push_back(std::move(component));
		return result;
	}

	template <typename T>
	T* GameObject::GetComponent() const
	{
		static_assert(std::is_base_of_v<Component, T>, "GetComponent<T>: T moet van Component erven");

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
