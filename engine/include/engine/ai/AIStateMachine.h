#pragma once

#include "engine/components/Component.h"

namespace engine
{

	// Finite state machine voor NPC-gedrag, zoals rondlopen, achtervolgen en terugkeren (US13).
	class AIStateMachine : public Component
	{
		public:
			// TODO(US13): states en overgangen op basis van afstand tot de speler.
			// TODO(US13 Medium): in te stellen zonder enginecode.
			void OnUpdate(float deltaTime) override;
	};

} // namespace engine
