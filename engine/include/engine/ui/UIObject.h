#pragma once

#include "engine/world/GameObject.h"

namespace engine
{

	// Base class for HUD and menus (US08). UI objects stay fixed on the screen,
	// do not move with the camera and are always drawn above the world.
	// The position in the Transform is in screen pixels.
	class UIObject : public GameObject
	{
		public:
			float width = 0.0f;
			float height = 0.0f;

			// TODO(US08 Medium): anchor (corner or center of the screen).
	};

} // namespace engine