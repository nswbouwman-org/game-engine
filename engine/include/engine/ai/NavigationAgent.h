#pragma once

#include "engine/components/Component.h"
#include "engine/core/Point.h"

namespace engine
{

	// Makes an NPC walk along a path to a destination, around obstacles (US13).
	// The path comes from INavigationFacade. NavigationFacade implements that with libtcod.
	class NavigationAgent : public Component
	{
		public:
			float speed = 100.0f; // pixels per second

			void SetDestination(Point destination);
			void OnUpdate(float deltaTime) override;

		private:
			Point m_destination;
	};

} // namespace engine