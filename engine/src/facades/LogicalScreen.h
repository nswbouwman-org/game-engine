#pragma once

#include "engine/core/Point.h"

namespace engine
{

	// The game is drawn in this resolution and scaled to the window, so a larger
	// window enlarges the picture instead of revealing more of the level.
	constexpr float LogicalWidth = 1280.0f;
	constexpr float LogicalHeight = 720.0f;

	// Letterbox in normalized window coordinates (0..1).
	inline void LogicalViewport(float windowWidth, float windowHeight, float& x, float& y, float& width, float& height)
	{
		x = 0.0f;
		y = 0.0f;
		width = 1.0f;
		height = 1.0f;
		if (windowWidth <= 0.0f || windowHeight <= 0.0f)
			return;

		const float target = LogicalWidth / LogicalHeight;
		const float windowAspect = windowWidth / windowHeight;
		if (windowAspect > target)
		{
			width = target / windowAspect;
			x = (1.0f - width) * 0.5f;
		}
		else
		{
			height = windowAspect / target;
			y = (1.0f - height) * 0.5f;
		}
	}

	inline Point WindowToLogical(Point windowPixel, float windowWidth, float windowHeight)
	{
		float viewportX = 0.0f;
		float viewportY = 0.0f;
		float viewportWidth = 1.0f;
		float viewportHeight = 1.0f;
		LogicalViewport(windowWidth, windowHeight, viewportX, viewportY, viewportWidth, viewportHeight);

		const float left = viewportX * windowWidth;
		const float top = viewportY * windowHeight;
		const float width = viewportWidth * windowWidth;
		const float height = viewportHeight * windowHeight;
		if (width <= 0.0f || height <= 0.0f)
			return windowPixel;

		return { (windowPixel.x - left) / width * LogicalWidth, (windowPixel.y - top) / height * LogicalHeight };
	}

} // namespace engine
