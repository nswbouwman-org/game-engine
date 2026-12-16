#include "facades/NavigationFacade.h"

namespace engine
{

	void NavigationFacade::CreateGrid(int width, int height)
	{
		m_width = width;
		m_height = height;
		m_map = std::make_unique<TCODMap>(width, height);
		m_map->clear(true, true); // every cell see-through and walkable
	}

	void NavigationFacade::SetBlocked(GridCell cell)
	{
		if (IsInside(cell))
			m_map->setProperties(cell.x, cell.y, false, false); // a wall blocks walking and sight
	}

	bool NavigationFacade::IsWalkable(GridCell cell) const
	{
		return IsInside(cell) && m_map->isWalkable(cell.x, cell.y);
	}

	std::vector<GridCell> NavigationFacade::FindPath(GridCell start, GridCell goal) const
	{
		std::vector<GridCell> path;
		if (!IsWalkable(start) || !IsWalkable(goal))
			return path; // unreachable: an empty path, no crash

		// A* from libtcod. compute returns false when there is no route.
		TCODPath search(m_map.get());
		if (!search.compute(start.x, start.y, goal.x, goal.y))
			return path;

		for (int index = 0; index < search.size(); ++index)
		{
			GridCell cell;
			search.get(index, &cell.x, &cell.y);
			path.push_back(cell);
		}
		return path;
	}

	bool NavigationFacade::HasLineOfSight(GridCell from, GridCell to) const
	{
		if (!IsInside(from) || !IsInside(to))
			return false;

		// Bresenham line from libtcod: every cell between the two ends must be see-through.
		for (auto [x, y] : tcod::BresenhamLine({ from.x, from.y }, { to.x, to.y }).without_endpoints())
		{
			if (!m_map->isTransparent(x, y))
				return false;
		}
		return true;
	}

	bool NavigationFacade::IsInside(GridCell cell) const
	{
		return m_map != nullptr && cell.x >= 0 && cell.y >= 0 && cell.x < m_width && cell.y < m_height;
	}

} // namespace engine
