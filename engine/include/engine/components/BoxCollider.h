// Copyright (c) 2026 Team F
#pragma once

#include "engine/core/Point.h"
#include "engine/core/Rect.h"
#include "engine/world/Component.h"

namespace engine
{

/**
 * Axis-aligned footprint in pixels, centered on the object plus offset.
 * The validation game uses it so the player walks around obstacles. Physics comes later.
 */
class BoxCollider : public Component
{
public:
	float width = 32.f;
	float height = 32.f;
	Point offset;

	Rect GetWorldBounds() const;
};

}
