#pragma once
#include "engine/world/Transform.h"

namespace engine
{

	class GameObject;
	class Scene;

	// Base class for everything you attach to a GameObject, like in Unity.
	//
	// Lifecycle:
	//   OnStart()   once, just before the first OnUpdate
	//   OnUpdate()  every frame, when the component and GameObject are active
	//   OnRender()  every frame after update; components that draw override this
	//   OnDestroy() when the component or its GameObject is cleaned up
	//
	// Note: in the constructor the component is not yet attached to a GameObject.
	// Get other components and services in OnStart instead.
	class Component
	{
		public:
			virtual ~Component() = default;

			virtual void OnStart() {}
			virtual void OnUpdate(float /*deltaTime*/) {}
			virtual void OnRender() {}
			virtual void OnDestroy() {}

			GameObject* GetGameObject() const;
			Transform& GetTransform() const;
			Scene* GetScene() const;

			bool IsActive() const;
			void SetActive(bool isActive);

		private:
			friend class GameObject; // GameObject sets the owner and internal flags

			GameObject* m_gameObject = nullptr;
			bool m_isActive = true;
			bool m_hasStarted = false;
			bool m_isMarkedForRemoval = false;
	};

} // namespace engine