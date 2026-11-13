#pragma once

#include <memory>
#include <unordered_map>
#include <vector>

#include "engine/events/Event.h"
#include "engine/events/IEventListener.h"

namespace engine
{

	// Modules roepen elkaar niet direct aan, maar zetten een event op de queue
	// (Event Queue-patroon). Engine roept Dispatch één keer per frame aan, na physics.
	class EventQueue
	{
		public:
			// De queue wordt eigenaar van het event.
			void Push(std::unique_ptr<Event> event);

			void Subscribe(EventType type, IEventListener* listener);
			void Unsubscribe(EventType type, IEventListener* listener);

			// Verdeelt de events die er nu staan. Events die tijdens het verdelen
			// worden toegevoegd, komen de volgende frame aan de beurt.
			void Dispatch();

		private:
			std::vector<std::unique_ptr<Event>> m_events;
			std::unordered_map<EventType, std::vector<IEventListener*>> m_listeners;
	};

} // namespace engine
