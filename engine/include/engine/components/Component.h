#pragma once
#include "engine/world/Transform.h"

namespace engine
{

	class GameObject;
	class Scene;

	// Basisklasse voor alles wat je aan een GameObject hangt, net als in Unity.
	//
	// Levenscyclus:
	//   OnStart()   één keer, vlak voor de eerste OnUpdate
	//   OnUpdate()  elke frame, als het component én het GameObject actief zijn
	//   OnRender()  elke frame na de update; componenten die iets tekenen overschrijven dit
	//   OnDestroy() als het component of zijn GameObject wordt opgeruimd
	//
	// Let op: in de constructor hangt het component nog niet aan een GameObject.
	// Haal andere componenten en services dus op in OnStart.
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
			friend class GameObject; // GameObject zet de eigenaar en de interne vlaggen

			GameObject* m_gameObject = nullptr;
			bool m_isActive = true;
			bool m_hasStarted = false;
			bool m_isMarkedForRemoval = false;
	};

} // namespace engine
