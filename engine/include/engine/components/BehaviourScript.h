#pragma once

#include <vector>

#include "engine/components/Component.h"
#include "engine/events/IEventListener.h"

namespace engine
{

	// Base class for custom in-game behaviour, like MonoBehaviour in Unity.
	//
	//     class PlayerController : public engine::BehaviourScript
	//     {
	//         void OnUpdate(float deltaTime) override { ... }
	//     };
	//
	// Want to receive events? Call SubscribeTo in OnStart and override OnEvent.
	// The script unregisters itself when it is cleaned up.
	class BehaviourScript : public Component, public IEventListener
	{
		public:
			~BehaviourScript() override;

			void OnEvent(const Event& /*event*/) override {}

		protected:
			void SubscribeTo(EventType type);

		private:
			std::vector<EventType> m_subscriptions;
	};

} // namespace engine