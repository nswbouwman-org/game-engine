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

			// A new grid of width x height cells. Every cell starts walkable.
			virtual void CreateGrid(int width, int height) = 0;
			virtual void SetBlocked(GridCell cell) = 0;
			virtual bool IsWalkable(GridCell cell) const = 0; // false outside the grid

			// The cells from start to goal, without start. Empty when the goal is unreachable (no crash).
			virtual std::vector<GridCell> FindPath(GridCell start, GridCell goal) const = 0;

			// True when no blocked cell lies on the straight line between the two cells.
			virtual bool HasLineOfSight(GridCell from, GridCell to) const = 0;
	};

} // namespace engine
