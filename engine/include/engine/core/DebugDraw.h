#pragma once

#include "engine/core/Color.h"
#include "engine/core/Point.h"

namespace engine
{

	// Lijnen en rechthoeken tekenen om te debuggen, bijvoorbeeld colliders (US14)
	// of de route van een NPC (US13). Wordt als laatste getekend, boven alles.
	class DebugDraw
	{
		public:
			static void DrawLine(Point from, Point to, Color color);
			static void DrawRect(Point position, float width, float height, Color color);
	};

} // namespace engine
