#pragma once

#include "engine/core/Point.h"
#include "engine/input/KeyCode.h"
#include "engine/input/MouseButton.h"

namespace engine
{
	class IKeyListener;
	class IMouseListener;

	class IInputFacade
	{
		public:
			virtual ~IInputFacade() = default;

			// Reads all window events. Engine calls this once per frame.
			virtual void Poll() = 0;
			virtual bool IsCloseRequested() const = 0;
			virtual void RequestClose() = 0;

			virtual bool IsKeyHeld(KeyCode key) const = 0;
			virtual bool IsKeyPressed(KeyCode key) const = 0;  // pressed this frame
			virtual bool IsKeyReleased(KeyCode key) const = 0; // released this frame

			virtual bool IsMouseButtonHeld(MouseButton button) const = 0;
			virtual bool IsMouseButtonPressed(MouseButton button) const = 0;
			virtual bool IsMouseButtonReleased(MouseButton button) const = 0;
			virtual Point GetMousePosition() const = 0;

			// Sum of mouse-wheel notches this frame (positive = away from user / "up").
			virtual float GetMouseWheelDelta() const = 0;

			// Input events (US03 Medium). Poll() sends every change to the registered listeners.
			virtual void AddKeyListener(IKeyListener* listener) = 0;
			virtual void RemoveKeyListener(IKeyListener* listener) = 0;
			virtual void AddMouseListener(IMouseListener* listener) = 0;
			virtual void RemoveMouseListener(IMouseListener* listener) = 0;
	};

} // namespace engine
