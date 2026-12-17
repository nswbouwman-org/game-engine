#pragma once

#include <string>

#include "engine/core/Color.h"
#include "engine/core/IntRect.h"
#include "engine/core/Point.h"

namespace engine
{

	// Drawing for one frame. Components call this interface.
	// RenderFacade implements it with SFML, and another implementation can replace that one.
	class IRenderFacade
	{
		public:
			virtual ~IRenderFacade() = default;

			virtual void BeginFrame(Color clearColor) = 0;
			virtual void EndFrame() = 0;
			virtual bool IsOpen() const = 0;

			// Draw the world from the camera, or draw UI in screen pixels (US08).
			virtual void SetWorldView(Point center, float zoom) = 0;
			virtual void SetScreenView() = 0;

			virtual Point GetWindowSize() const = 0;

			// sourceRect empty (width/height <= 0) draws the full texture.
			virtual void DrawSprite(const std::string& texturePath, Point position, float rotation, Point scale,
				Color tint, IntRect sourceRect) = 0;

			// Position is the top-left corner of the text.
			virtual void DrawText(
				const std::string& text, const std::string& fontPath, unsigned size, Point position, Color color) = 0;

			virtual float MeasureTextWidth(const std::string& text, const std::string& fontPath, unsigned size) = 0;

			// Position is the top-left corner of the rectangle.
			virtual void DrawRect(Point position, Point size, Color color) = 0;

			// A thin line, for DebugDraw (US13).
			virtual void DrawLine(Point from, Point to, Color color) = 0;
	};

} // namespace engine