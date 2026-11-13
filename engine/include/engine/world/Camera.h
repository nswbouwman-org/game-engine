// Copyright (c) 2026 Team F
#pragma once

#include "engine/core/Color.h"
#include "engine/world/GameObject.h"

namespace engine
{

/**
 * The view onto the world. backgroundColor is the clear color when the level does not set one.
 */
class Camera : public GameObject
{
public:
	Color backgroundColor{ 0.20f, 0.36f, 0.22f, 1.f };
	float aspectWidth = 1280.f;
	float aspectHeight = 720.f;
	float zoom = 1.f;
};

}
