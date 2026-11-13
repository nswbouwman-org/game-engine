// Copyright (c) 2026 Team F
#pragma once

namespace engine
{

/**
 * An axis-aligned rectangle. x and y are the top-left corner, in pixels.
 */
struct Rect
{
	float x = 0.f;
	float y = 0.f;
	float width = 0.f;
	float height = 0.f;

	/** Returns true when the two rectangles overlap. Edges that only touch do not count. */
	bool Intersects(const Rect& other) const
	{
		return x < other.x + other.width
			&& x + width > other.x
			&& y < other.y + other.height
			&& y + height > other.y;
	}
};

}
