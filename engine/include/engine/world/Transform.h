#pragma once

#include "engine/core/Point.h"

namespace engine
{

	// Positie, rotatie en schaal van een GameObject, ten opzichte van zijn parent.
	// Elk GameObject heeft altijd precies één Transform.
	struct Transform
	{
			Point position;        // pixels
			float rotation = 0.0f; // graden, met de klok mee
			Point scale{ 1.0f, 1.0f };
	};

} // namespace engine
