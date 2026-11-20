#pragma once

#include <vector>

namespace engine
{

	struct GridCell
	{
			int x = 0;
			int y = 0;
	};

	// Computes paths and vision on a grid with libtcod (US13). Internal: engine only.
	// libtcod is included only in NavigationSystem.cpp.
	class NavigationSystem
	{
		public:
			// Returns an empty path when the goal is unreachable (no crash).
			std::vector<GridCell> FindPath(GridCell start, GridCell goal) const;

			// TODO(US13): build grid from static colliders (TCODMap),
			//             line of sight (computeFov), Dijkstra map for chasing.
	};

} // namespace engine