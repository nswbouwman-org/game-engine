#pragma once

#include <vector>

namespace engine
{

	struct GridCell
	{
			int x = 0;
			int y = 0;
	};

	// Pathfinding and vision on a grid (US13).
	// NavigationFacade implements this with libtcod.
	class INavigationFacade
	{
		public:
			virtual ~INavigationFacade() = default;

			// Returns an empty path when the goal is unreachable (no crash).
			virtual std::vector<GridCell> FindPath(GridCell start, GridCell goal) const = 0;
	};

} // namespace engine
