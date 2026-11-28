#pragma once

#include "engine/core/Point.h"
#include "engine/input/MouseButton.h"

namespace engine
{

	// Implement this to receive a callback on mouse input (US03 Medium).
	// Register with Input::Add...Listener(this), or in a BehaviourScript with ListenToKeys() / ListenToMouse().
	class IMouseListener
	{
		public:
			virtual ~IMouseListener() = default;
			virtual void OnMouseMoved(Point position) = 0;
			virtual void OnMousePressed(MouseButton button, Point position) = 0;
			virtual void OnMouseReleased(MouseButton button, Point position) = 0;
	};

} // namespace engine
