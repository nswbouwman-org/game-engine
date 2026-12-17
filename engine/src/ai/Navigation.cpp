#include "engine/ai/Navigation.h"

#include <cmath>

#include "engine/ai/NavigationAgent.h"
#include "engine/components/BoxCollider.h"
#include "engine/world/GameObject.h"
#include "engine/world/Scene.h"
#include "facades/INavigationFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		// Where the grid lies in the world. BuildGrid sets these.
		Point g_origin;
		float g_cellSize = 32.0f;

		GridCell ToCell(Point position)
		{
			return { static_cast<int>(std::floor((position.x - g_origin.x) / g_cellSize)),
				static_cast<int>(std::floor((position.y - g_origin.y) / g_cellSize)) };
		}

		Point CellCenter(GridCell cell)
		{
			return { g_origin.x + (static_cast<float>(cell.x) + 0.5f) * g_cellSize,
				g_origin.y + (static_cast<float>(cell.y) + 0.5f) * g_cellSize };
		}

		// A point right next to a tree can fall in a blocked cell. Then a free neighbour cell is used.
		GridCell NearestWalkable(const INavigationFacade& navigation, GridCell cell)
		{
			if (navigation.IsWalkable(cell))
				return cell;

			for (int offsetY = -1; offsetY <= 1; ++offsetY)
			{
				for (int offsetX = -1; offsetX <= 1; ++offsetX)
				{
					const GridCell neighbour{ cell.x + offsetX, cell.y + offsetY };
					if (navigation.IsWalkable(neighbour))
						return neighbour;
				}
			}
			return cell;
		}

		bool BlocksTheWay(const GameObject& object, const BoxCollider& collider)
		{
			return !collider.isTrigger && object.IsActiveInWorld() && object.tag != "Player" &&
				   object.GetComponent<NavigationAgent>() == nullptr;
		}

	} // namespace

	void Navigation::BuildGrid(Scene& scene, Point areaMin, Point areaMax, float cellSize)
	{
		INavigationFacade* navigation = ServiceLocator::Get<INavigationFacade>();
		if (navigation == nullptr || cellSize <= 0.0f)
			return;

		g_origin = areaMin;
		g_cellSize = cellSize;
		const int width = static_cast<int>(std::ceil((areaMax.x - areaMin.x) / cellSize));
		const int height = static_cast<int>(std::ceil((areaMax.y - areaMin.y) / cellSize));
		navigation->CreateGrid(width, height);

		// Block every cell that a collider covers, also when it covers only part of the cell.
		scene.ForEachGameObject(
			[&](GameObject& object)
			{
				const BoxCollider* collider = object.GetComponent<BoxCollider>();
				if (collider == nullptr || !BlocksTheWay(object, *collider))
					return;

				const Point center = object.GetWorldPosition() + collider->offset;
				const Point halfSize{ collider->width * 0.5f, collider->height * 0.5f };
				const GridCell first = ToCell(center - halfSize); // top-left corner
				const GridCell last = ToCell(center + halfSize);  // bottom-right corner
				for (int y = first.y; y <= last.y; ++y)
				{
					for (int x = first.x; x <= last.x; ++x)
						navigation->SetBlocked({ x, y });
				}
			});
	}

	std::vector<Point> Navigation::FindPath(Point from, Point to)
	{
		std::vector<Point> points;
		const INavigationFacade* navigation = ServiceLocator::Get<INavigationFacade>();
		if (navigation == nullptr)
			return points;

		const GridCell start = NearestWalkable(*navigation, ToCell(from));
		const GridCell goal = NearestWalkable(*navigation, ToCell(to));
		for (GridCell cell : navigation->FindPath(start, goal))
			points.push_back(CellCenter(cell));
		return points;
	}

	bool Navigation::HasLineOfSight(Point from, Point to)
	{
		const INavigationFacade* navigation = ServiceLocator::Get<INavigationFacade>();
		return navigation != nullptr && navigation->HasLineOfSight(ToCell(from), ToCell(to));
	}

	bool Navigation::IsWalkable(Point position)
	{
		const INavigationFacade* navigation = ServiceLocator::Get<INavigationFacade>();
		return navigation != nullptr && navigation->IsWalkable(ToCell(position));
	}

	bool Navigation::IsSameCell(Point first, Point second)
	{
		const GridCell a = ToCell(first);
		const GridCell b = ToCell(second);
		return a.x == b.x && a.y == b.y;
	}

} // namespace engine
