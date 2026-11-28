#include "navigation/NavigationSystem.h"

// #include <libtcod.hpp> // only here; see technical document 6.6

namespace engine
{

	std::vector<GridCell> NavigationSystem::FindPath(GridCell /*start*/, GridCell /*goal*/) const
	{
		// TODO(US13): use TCODPath.
		return {};
	}

} // namespace engine