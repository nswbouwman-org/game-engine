#pragma once

#include "engine/events/Event.h"

namespace engine
{

	// Implement this to receive events from the EventQueue.
	// In a BehaviourScript use SubscribeTo(EventType::...); see BehaviourScript.h.
	class IEventListener
	{
		public:
			virtual ~IEventListener() = default;
			virtual void OnEvent(const Event& event) = 0;
	};

} // namespace engine