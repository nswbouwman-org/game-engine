#pragma once

#include "engine/events/Event.h"

namespace engine
{

	class GameObject;

	// Pushed onto the EventQueue by physics at the start (Enter) and end (Exit)
	// of a collision (US14).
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