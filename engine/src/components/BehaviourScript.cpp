#include "engine/components/BehaviourScript.h"

#include "engine/core/Logger.h"
#include "engine/input/IKeyListener.h"
#include "engine/input/IMouseListener.h"
#include "engine/input/Input.h"
#include "services/EventQueue.h"
#include "services/ServiceLocator.h"

namespace engine
{

	BehaviourScript::~BehaviourScript()
	{
		// Unsubscribe, or EventQueue or the input would call a destroyed object later.
		if (EventQueue* queue = ServiceLocator::Get<EventQueue>())
		{
			for (EventType type : m_subscriptions)
				queue->Unsubscribe(type, this);
		}

		if (m_keyListener != nullptr)
			Input::RemoveKeyListener(m_keyListener);
		if (m_mouseListener != nullptr)
			Input::RemoveMouseListener(m_mouseListener);
	}

	void BehaviourScript::SubscribeTo(EventType type)
	{
		if (EventQueue* queue = ServiceLocator::Get<EventQueue>())
		{
			queue->Subscribe(type, this);
			m_subscriptions.push_back(type);
		}
	}

	void BehaviourScript::ListenToKeys()
	{
		auto* listener = dynamic_cast<IKeyListener*>(this);
		if (listener == nullptr)
		{
			Logger::LogError("ListenToKeys: this script does not implement IKeyListener");
			return;
		}
		m_keyListener = listener;
		Input::AddKeyListener(listener);
	}

	void BehaviourScript::ListenToMouse()
	{
		auto* listener = dynamic_cast<IMouseListener*>(this);
		if (listener == nullptr)
		{
			Logger::LogError("ListenToMouse: this script does not implement IMouseListener");
			return;
		}
		m_mouseListener = listener;
		Input::AddMouseListener(listener);
	}

} // namespace engine
