#include "services/EventQueue.h"

#include <algorithm>

namespace engine
{

	void EventQueue::Push(std::unique_ptr<Event> event)
	{
		if (event != nullptr)
			m_events.push_back(std::move(event));
	}

	void EventQueue::Subscribe(EventType type, IEventListener* listener)
	{
		std::vector<IEventListener*>& listeners = m_listeners[type];
		if (std::find(listeners.begin(), listeners.end(), listener) == listeners.end())
			listeners.push_back(listener);
	}

	void EventQueue::Unsubscribe(EventType type, IEventListener* listener)
	{
		auto found = m_listeners.find(type);
		if (found != m_listeners.end())
			std::erase(found->second, listener);
	}

	void EventQueue::Dispatch()
	{
		// Only events at this moment, so Dispatch cannot spin in an infinite loop.
		std::vector<std::unique_ptr<Event>> current;
		current.swap(m_events);

		for (const std::unique_ptr<Event>& event : current)
		{
			auto found = m_listeners.find(event->GetType());
			if (found == m_listeners.end())
				continue;

			// Copy: a listener may unsubscribe during OnEvent.
			const std::vector<IEventListener*> listeners = found->second;
			for (IEventListener* listener : listeners)
				listener->OnEvent(*event);
		}
	}

} // namespace engine