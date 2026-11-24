#pragma once

#include "engine/core/Point.h"
#include "engine/world/GameObject.h"

namespace engine
{

	enum class UIAnchor
	{
		TopLeft,
		TopCenter,
		TopRight,
		CenterLeft,
		Center,
		CenterRight,
		BottomLeft,
		BottomCenter,
		BottomRight
	};

	// Base class for HUD and menus (US08). UI objects stay fixed on the screen,
	// do not move with the camera and are always drawn above the world.
	// Transform.position is an offset from the chosen screen anchor.
	class UIObject : public GameObject
	{
		public:
			float width = 0.0f;
			float height = 0.0f;
			UIAnchor anchor = UIAnchor::TopLeft;

			// Screen-pixel position after applying the anchor to the current window size.
			Point GetScreenPosition() const;
	};

} // namespace engine
