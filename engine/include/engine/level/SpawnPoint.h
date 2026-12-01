#pragma once

#include <string>

#include "engine/core/Point.h"

namespace engine
{

	// A named place in a level, such as where the player starts.
	struct SpawnPoint
	{
			std::string name;
			Point position;
	};

} // namespace engine
