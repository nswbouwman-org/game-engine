#pragma once

#include <cstddef>
#include <vector>

#include "engine/components/Component.h"
#include "engine/core/Point.h"

namespace engine
{

	// Makes an NPC walk along a path to a destination, around obstacles (US13).
	// The path comes from Navigation, which uses libtcod. Build the grid first with Navigation::BuildGrid.
	class NavigationAgent : public Component
	{
		public:
			float speed = 100.0f; // pixels per second

			// A new route is only calculated when the destination moves to another cell of the grid.
			void SetDestination(Point destination);
			void Stop();

			bool HasPath() const; // false when the destination is reached or cannot be reached
			const std::vector<Point>& GetPath() const;

			void OnUpdate(float deltaTime) override;

		private:
			std::vector<Point> m_path;
			std::size_t m_nextPoint = 0; // the point of m_path the NPC walks to now
			Point m_destination;
			bool m_hasDestination = false;
	};

} // namespace engine
