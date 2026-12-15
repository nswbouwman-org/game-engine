#pragma once

#include <map>
#include <queue>
#include <utility>
#include <vector>

#include "facades/INavigationFacade.h"

namespace test
{

	// Fake navigation for unit tests: no libtcod. Finds routes with a simple breadth-first search
	// (straight steps only) and counts how often a route was asked for.
	class MockNavigationFacade : public engine::INavigationFacade
	{
		public:
			mutable int pathRequests = 0; // FindPath is const in the interface, but the mock still counts

			void CreateGrid(int width, int height) override
			{
				m_width = width;
				m_height = height;
				m_blocked.assign(static_cast<std::size_t>(width * height), false);
			}

			void SetBlocked(engine::GridCell cell) override
			{
				if (IsInside(cell))
					m_blocked[Index(cell)] = true;
			}

			bool IsWalkable(engine::GridCell cell) const override { return IsInside(cell) && !m_blocked[Index(cell)]; }

			std::vector<engine::GridCell> FindPath(engine::GridCell start, engine::GridCell goal) const override
			{
				++pathRequests;
				std::vector<engine::GridCell> path;
				if (!IsWalkable(start) || !IsWalkable(goal))
					return path;

				std::map<std::pair<int, int>, std::pair<int, int>> cameFrom;
				std::queue<engine::GridCell> open;
				open.push(start);
				cameFrom[{ start.x, start.y }] = { start.x, start.y };
				const int stepsX[] = { 1, -1, 0, 0 };
				const int stepsY[] = { 0, 0, 1, -1 };

				while (!open.empty())
				{
					const engine::GridCell cell = open.front();
					open.pop();
					if (cell.x == goal.x && cell.y == goal.y)
						break;
					for (int index = 0; index < 4; ++index)
					{
						const engine::GridCell next{ cell.x + stepsX[index], cell.y + stepsY[index] };
						if (IsWalkable(next) && cameFrom.find({ next.x, next.y }) == cameFrom.end())
						{
							cameFrom[{ next.x, next.y }] = { cell.x, cell.y };
							open.push(next);
						}
					}
				}

				if (cameFrom.find({ goal.x, goal.y }) == cameFrom.end())
					return path; // unreachable

				for (std::pair<int, int> at{ goal.x, goal.y }; at != std::make_pair(start.x, start.y);
					 at = cameFrom[at])
					path.insert(path.begin(), engine::GridCell{ at.first, at.second });
				return path;
			}

			bool HasLineOfSight(engine::GridCell from, engine::GridCell to) const override
			{
				// Good enough for tests: only straight horizontal lines are checked.
				if (from.y != to.y)
					return true;
				const int step = from.x < to.x ? 1 : -1;
				for (int x = from.x + step; x != to.x; x += step)
				{
					if (!IsWalkable({ x, from.y }))
						return false;
				}
				return true;
			}

		private:
			bool IsInside(engine::GridCell cell) const
			{
				return cell.x >= 0 && cell.y >= 0 && cell.x < m_width && cell.y < m_height;
			}

			std::size_t Index(engine::GridCell cell) const
			{
				return static_cast<std::size_t>(cell.y * m_width + cell.x);
			}

			int m_width = 0;
			int m_height = 0;
			std::vector<bool> m_blocked;
	};

} // namespace test
