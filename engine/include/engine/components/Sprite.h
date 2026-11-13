// Copyright (c) 2026 Team F
#pragma once

#include <string>

#include "engine/core/Color.h"
#include "engine/world/Component.h"

namespace engine
{

/**
 * Draws a texture at the GameObject's world transform. The pivot is the center of the texture.
 */
class Sprite : public Component
{
public:
	std::string texturePath;
	Color tint{ 1.f, 1.f, 1.f, 1.f };

	void Render();
};

}
