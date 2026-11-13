// Copyright (c) 2026 Team F
#pragma once

#include "engine/core/Point.h"

namespace engine
{

/**
 * Local position, clockwise rotation in degrees, and scale of a GameObject.
 * Scale starts at (1, 1). The pivot used when drawing is the center of the sprite.
 */
struct Transform
{
	Point position;
	float rotation = 0.f;
	Point scale{ 1.f, 1.f };
};

}
