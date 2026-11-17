#pragma once

#include "engine/core/Point.h"
#include "engine/input/KeyCode.h"
#include "engine/input/MouseButton.h"

namespace engine
{

	class IInputFacade
	{
		public:
			virtual ~IInputFacade() = default;

			// Leest alle events van het venster. Engine roept dit één keer per frame aan.
			virtual void Poll() = 0;
			virtual bool IsCloseRequested() const = 0;

			virtual bool IsKeyHeld(KeyCode key) const = 0;
			virtual bool IsKeyPressed(KeyCode key) const = 0;  // deze frame ingedrukt
			virtual bool IsKeyReleased(KeyCode key) const = 0; // deze frame losgelaten

			virtual bool IsMouseButtonHeld(MouseButton button) const = 0;
			virtual bool IsMouseButtonPressed(MouseButton button) const = 0;
			virtual bool IsMouseButtonReleased(MouseButton button) const = 0;
			virtual Point GetMousePosition() const = 0;

			// TODO(US03 Medium): AddKeyListener / AddMouseListener.
	};

} // namespace engine
