#pragma once

#include "engine/events/Event.h"

namespace engine
{

	class GameObject;

	// Wordt door physics op de EventQueue gezet bij het begin (Enter) en einde (Exit)
	// van een botsing (US14).
	class CollisionEvent : public Event
	{
		public:
			enum class Phase
			{
				Enter,
				Exit,
			};

			CollisionEvent(GameObject* first, GameObject* second, Phase collisionPhase)
				: a(first)
				, b(second)
				, phase(collisionPhase)
			{
			}

			EventType GetType() const override { return EventType::Collision; }

			GameObject* a = nullptr;
			GameObject* b = nullptr;
			Phase phase = Phase::Enter;
	};

} // namespace engine
