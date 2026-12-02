#pragma once

#include "engine/core/Color.h"
#include "engine/world/GameObject.h"

namespace engine
{

	// The view onto the world. The center of the screen is at the camera's world position.
	// Parent the camera to the player (SetParent) to make it follow.
	class Camera : public GameObject
	{
		public:
			Color backgroundColor{ 0.0f, 0.0f, 0.0f, 1.0f };
			float zoom = 1.0f; // 2 = twice as close
	};

} // namespace engine