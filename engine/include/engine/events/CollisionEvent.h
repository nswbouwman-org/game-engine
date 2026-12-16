#pragma once

#include "engine/events/Event.h"

namespace engine
{

	class GameObject;

	// Pushed onto the EventQueue by physics at the start (Enter) and end (Exit)
	// of a collision (US14).
	//
	// Triggers (Collider::isTrigger) send the same event with isTrigger set to true. For a trigger, a is the
	// object with the trigger and b is the object that entered or left it. For a normal collision the order
	// of a and b is not defined: check both.
	//
	// Every script that listens to EventType::Collision gets every collision in the scene,
	// so check whether your own object is a or b:
	//
	//     const auto& collision = static_cast<const engine::CollisionEvent&>(event);
	//     if (collision.a != GetGameObject() && collision.b != GetGameObject())
	//         return;
	//
	// An object that is destroyed while it still touches something does not send an Exit event.
	class CollisionEvent : public Event
	{
		public:
			enum class Phase
			{
				Enter,
				Exit,
			};

			CollisionEvent(GameObject* first, GameObject* second, Phase collisionPhase, bool triggerEvent = false)
				: a(first)
				, b(second)
				, phase(collisionPhase)
				, isTrigger(triggerEvent)
			{
			}

			EventType GetType() const override { return EventType::Collision; }

			GameObject* a = nullptr;
			GameObject* b = nullptr;
			Phase phase = Phase::Enter;
			bool isTrigger = false;
	};

} // namespace engine
