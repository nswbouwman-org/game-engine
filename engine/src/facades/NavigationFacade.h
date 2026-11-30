#pragma once

#include "facades/INavigationFacade.h"

namespace engine
{

	// Pathfinding and vision with libtcod (US13).
	// This header is internal, so it may include libtcod.
	class NavigationFacade : public INavigationFacade
	{
		public:
			std::vector<GridCell> FindPath(GridCell start, GridCell goal) const override;

			// TODO(US13): build grid from static colliders (TCODMap),
			//             line of sight (computeFov), Dijkstra map for chasing.
	};

} // namespace engine
