#pragma once

#include "engine/events/Event.h"

namespace engine
{

	// Implementeer dit om events te ontvangen van de EventQueue.
	// In een BehaviourScript gebruik je SubscribeTo(EventType::...), zie BehaviourScript.h.
	class IEventListener
	{
		public:
			virtual ~IEventListener() = default;
			virtual void OnEvent(const Event& event) = 0;
	};

} // namespace engine
