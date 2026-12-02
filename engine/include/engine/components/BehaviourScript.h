#pragma once

#include <vector>

#include "engine/components/Component.h"
#include "engine/events/IEventListener.h"

namespace engine
{
	class IKeyListener;
	class IMouseListener;

	// Base class for custom in-game behaviour, like MonoBehaviour in Unity.
	//
	//     class PlayerController : public engine::BehaviourScript
	//     {
	//         void OnUpdate(float deltaTime) override { ... }
	//     };
	//
	// Want to receive events? Call SubscribeTo in OnStart and override OnEvent.
	// The script unregisters itself when it is cleaned up.
	//
	// Want to receive input events (US03)? Also implement IKeyListener and/or IMouseListener
	// and call ListenToKeys() / ListenToMouse() in OnStart.

	class BehaviourScript : public Component, public IEventListener
	{
		public:
			~BehaviourScript() override;

			void OnEvent(const Event& /*event*/) override {}

		protected:
			void SubscribeTo(EventType type);

			void ListenToKeys();  // this script must also implement IKeyListener
			void ListenToMouse(); // this script must also implement IMouseListener

		private:
			std::vector<EventType> m_subscriptions;

			// Stored when registering: in the destructor, dynamic_cast can no longer reach the subclass.
			IKeyListener* m_keyListener = nullptr;
			IMouseListener* m_mouseListener = nullptr;
	};

} // namespace engine
