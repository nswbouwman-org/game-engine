#include "engine/components/BehaviourScript.h"

#include "services/EventQueue.h"
#include "services/ServiceLocator.h"

namespace engine
{

	BehaviourScript::~BehaviourScript()
	{
		// Afmelden, anders roept de EventQueue straks een verwijderd object aan.
		if (EventQueue* queue = ServiceLocator::Get<EventQueue>())
		{
			for (EventType type : m_subscriptions)
				queue->Unsubscribe(type, this);
		}
	}

	void BehaviourScript::SubscribeTo(EventType type)
	{
		if (EventQueue* queue = ServiceLocator::Get<EventQueue>())
		{
			queue->Subscribe(type, this);
			m_subscriptions.push_back(type);
		}
	}

} // namespace engine
