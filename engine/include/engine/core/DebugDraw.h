#pragma once

#include <cstddef>
#include <string>

#include "engine/core/Color.h"
#include "engine/core/Point.h"

namespace engine
{

	// Draw lines, rectangles and text for debugging, for example colliders (US14)
	// or an NPC path and state (US13). Drawn last, on top of the world, in world pixels.
	// Off by default; F2 turns it on and off. What you draw is shown for one frame.
	class DebugDraw
	{
		public:
			static void DrawLine(Point from, Point to, Color color);
			static void DrawRect(Point position, float width, float height, Color color);
			// Small text, for example the state of an NPC.
			static void DrawLabel(Point position, const std::string& text, Color color);

			static void SetEnabled(bool isEnabled);
			static bool IsEnabled();

			// How many lines are waiting to be drawn this frame. For unit tests of the debug view.
			static std::size_t GetLineCount();

		private:
			friend class Engine; // only Engine draws the collected shapes, at the end of the frame

			static void Render();
			static void Clear();
	};

} // namespace engine
