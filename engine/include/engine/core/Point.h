#pragma once

namespace engine
{

	// Een 2D-punt of -vector in pixels.
	// (0, 0) is linksboven in de wereld, x loopt naar rechts en y naar beneden.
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
