#pragma once

#include <vector>

#include "engine/core/Point.h"

namespace engine
{

	class Scene;

	// The pathfinding grid for NPCs (US13). The world is split into square cells; a cell under an obstacle
	// is blocked. NavigationAgent and AIStateMachine use this.
	//
	//     // In Scene::OnStart, once the objects of the level exist:
	//     engine::Navigation::BuildGrid(*this, { 0.0f, 0.0f }, { 3072.0f, 1920.0f }, 32.0f);
	class Navigation
	{
		public:
			// Builds the grid for the area between areaMin and areaMax (world pixels).
			// Every BoxCollider blocks the cells it covers, except triggers, the player (tag "Player")
			// and NPCs (objects with a NavigationAgent), because those move.
			static void BuildGrid(Scene& scene, Point areaMin, Point areaMax, float cellSize = 32.0f);

			// Route from one point to another, around obstacles, as the middles of the cells on the way.
			// Empty when the goal cannot be reached.
			static std::vector<Point> FindPath(Point from, Point to);

			// True when no obstacle stands on the straight line between the two points.
			static bool HasLineOfSight(Point from, Point to);

			static bool IsWalkable(Point position);
			static bool IsSameCell(Point first, Point second);
	};

} // namespace engine
