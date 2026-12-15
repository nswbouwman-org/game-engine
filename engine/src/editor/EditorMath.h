#pragma once

#include "engine/core/Point.h"
#include "engine/world/Camera.h"

namespace engine::editor_math
{

	// Screen pixels (top-left origin) <-> world, matching RenderFacade::SetWorldView.
	inline Point ScreenToWorld(Point screen, Point windowSize, const Camera& camera)
	{
		const float zoom = camera.zoom > 0.0f ? camera.zoom : 1.0f;
		const Point center = camera.GetWorldPosition();
		const float viewW = windowSize.x / zoom;
		const float viewH = windowSize.y / zoom;
		return { center.x - viewW * 0.5f + screen.x / zoom, center.y - viewH * 0.5f + screen.y / zoom };
	}

	inline Point WorldToScreen(Point world, Point windowSize, const Camera& camera)
	{
		const float zoom = camera.zoom > 0.0f ? camera.zoom : 1.0f;
		const Point center = camera.GetWorldPosition();
		const float viewW = windowSize.x / zoom;
		const float viewH = windowSize.y / zoom;
		return { (world.x - (center.x - viewW * 0.5f)) * zoom, (world.y - (center.y - viewH * 0.5f)) * zoom };
	}

	inline bool PointInAabb(Point point, Point center, float halfW, float halfH)
	{
		return point.x >= center.x - halfW && point.x <= center.x + halfW && point.y >= center.y - halfH &&
			   point.y <= center.y + halfH;
	}

} // namespace engine::editor_math
