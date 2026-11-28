#pragma once

#include "engine/core/Point.h"

namespace engine
{

	// Position, rotation and scale of a GameObject, relative to its parent.
	// Every GameObject always has exactly one Transform.
	struct Transform
	{
			Point position;        // pixels
			float rotation = 0.0f; // degrees, clockwise
			Point scale{ 1.0f, 1.0f };
	};

} // namespace engine