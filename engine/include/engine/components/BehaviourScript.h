#pragma once

#include <vector>

#include "engine/components/Component.h"
#include "engine/events/IEventListener.h"

namespace engine
{

	// Basisklasse voor eigen gedrag in de game, zoals MonoBehaviour in Unity.
	//
	//     class PlayerController : public engine::BehaviourScript
	//     {
	//         void OnUpdate(float deltaTime) override { ... }
	//     };
	//
	// Wil je events ontvangen? Roep SubscribeTo aan in OnStart en overschrijf OnEvent.
	// Het script meldt zich vanzelf weer af als het wordt opgeruimd.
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
