#include "facades/NavigationFacade.h"

// #include <libtcod.hpp> // see technical document 6.6

namespace engine
{

	std::vector<GridCell> NavigationFacade::FindPath(GridCell /*start*/, GridCell /*goal*/) const
	{
		// TODO(US13): use TCODPath.
		return {};
	}

} // namespace engine
