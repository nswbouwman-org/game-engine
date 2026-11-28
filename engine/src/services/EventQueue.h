#pragma once

#include <memory>
#include <unordered_map>
#include <vector>

#include "engine/events/Event.h"
#include "engine/events/IEventListener.h"

namespace engine
{

	// Modules do not call each other directly; they enqueue an event (Event Queue pattern).
	// Engine calls Dispatch once per frame, after physics.
	class EventQueue
	{
		public:
			// The queue owns the event.
			void Push(std::unique_ptr<Event> event);

			void Subscribe(EventType type, IEventListener* listener);
			void Unsubscribe(EventType type, IEventListener* listener);

			// Dispatches events currently in the queue. Events added during dispatch are handled next frame.
			void Dispatch();

		private:
			std::vector<std::unique_ptr<Event>> m_events;
			std::unordered_map<EventType, std::vector<IEventListener*>> m_listeners;
	};

} // namespace engine