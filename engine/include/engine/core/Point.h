#pragma once

namespace engine
{

	// A 2D point or vector in pixels.
	// (0, 0) is top-left in the world, x increases to the right and y downward.
	struct Point
	{
			float x = 0.0f;
			float y = 0.0f;
	};

	inline Point operator+(Point a, Point b)
	{
		return { a.x + b.x, a.y + b.y };
	}
	inline Point operator-(Point a, Point b)
	{
		return { a.x - b.x, a.y - b.y };
	}
	inline Point operator*(Point p, float factor)
	{
		return { p.x * factor, p.y * factor };
	}
	inline Point& operator+=(Point& a, Point b)
	{
		a.x += b.x;
		a.y += b.y;
		return a;
	}

} // namespace engine