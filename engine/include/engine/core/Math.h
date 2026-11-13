// Copyright (c) 2026 Team F
#pragma once

#include <cmath>

#include "engine/core/Point.h"

namespace engine
{

inline constexpr float kDegreesToRadians = 0.01745329251f;

/** Rotates a point clockwise. Y grows downward, matching the world axes. */
inline Point RotateClockwise(Point point, float degrees)
{
	const float radians = degrees * kDegreesToRadians;
	const float cosine = std::cos(radians);
	const float sine = std::sin(radians);
	return Point{
		point.x * cosine - point.y * sine,
		point.x * sine + point.y * cosine
	};
}

}
