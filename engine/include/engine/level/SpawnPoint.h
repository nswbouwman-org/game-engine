// Copyright (c) 2026 Team F
#pragma once

#include <string>

#include "engine/core/Point.h"

namespace engine
{

/**
 * A named place in a level, such as the player start.
 */
struct SpawnPoint
{
	std::string name;
	Point position;
};

}
