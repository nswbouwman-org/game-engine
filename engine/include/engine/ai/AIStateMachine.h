#pragma once

#include "engine/components/Component.h"

namespace engine
{

	// Finite state machine for NPC behaviour, such as wandering, chasing and returning (US13).
	class AIStateMachine : public Component
	{
		public:
			// TODO(US13): states and transitions based on distance to the player.
			// TODO(US13 Medium): configurable without engine code.
			void OnUpdate(float deltaTime) override;
	};

} // namespace engine