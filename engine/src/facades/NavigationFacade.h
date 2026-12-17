#pragma once

#include <memory>

#include <libtcod/bresenham.hpp>
#include <libtcod/fov.hpp>
#include <libtcod/path.hpp>

#include "facades/INavigationFacade.h"

namespace engine
{

	// Pathfinding and vision with libtcod (US13).
	// TCODMap remembers which cells are walkable, TCODPath finds the route with A*.
	// This header is internal, so it may include libtcod.
	class NavigationFacade : public INavigationFacade
	{
		public:
			void CreateGrid(int width, int height) override;
			void SetBlocked(GridCell cell) override;
			bool IsWalkable(GridCell cell) const override;

			std::vector<GridCell> FindPath(GridCell start, GridCell goal) const override;
			bool HasLineOfSight(GridCell from, GridCell to) const override;

		private:
			bool IsInside(GridCell cell) const;

			std::unique_ptr<TCODMap> m_map;
			int m_width = 0;
			int m_height = 0;
	};

} // namespace engine
