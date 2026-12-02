#pragma once

#include "engine/core/Color.h"
#include "engine/core/Point.h"

namespace engine
{

	// Draw lines and rectangles for debugging, for example colliders (US14)
	// or an NPC path (US13). Drawn last, on top of everything.
	class DebugDraw
	{
		public:
			static void DrawLine(Point from, Point to, Color color);
			static void DrawRect(Point position, float width, float height, Color color);
	};

} // namespace engine