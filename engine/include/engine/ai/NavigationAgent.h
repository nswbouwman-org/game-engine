#pragma once

#include "engine/components/Component.h"
#include "engine/core/Point.h"

namespace engine
{

	// Laat een NPC via een route naar een doel lopen, om obstakels heen (US13).
	// De route komt van het NavigationSystem (libtcod) in engine/src/navigation.
	class NavigationAgent : public Component
	{
		public:
			float speed = 100.0f; // pixels per seconde

			void SetDestination(Point destination);
			void OnUpdate(float deltaTime) override;

		private:
			Point m_destination;
	};

} // namespace engine
