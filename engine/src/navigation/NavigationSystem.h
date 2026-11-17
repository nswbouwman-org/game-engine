#pragma once

#include <vector>

namespace engine
{

	struct GridCell
	{
			int x = 0;
			int y = 0;
	};

	// Berekent routes en zicht op een raster met libtcod (US13). Intern: alleen voor de engine.
	// libtcod wordt alleen in NavigationSystem.cpp geïncludeerd.
	class NavigationSystem
	{
		public:
			// Geeft een lege route bij een onbereikbaar doel (geen crash).
			std::vector<GridCell> FindPath(GridCell start, GridCell goal) const;

			// TODO(US13): raster opbouwen uit statische colliders (TCODMap),
			//             line of sight (computeFov), Dijkstra-kaart voor achtervolgen.
	};

} // namespace engine
