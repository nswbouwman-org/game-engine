#pragma once

#include "engine/core/Point.h"
#include "engine/input/KeyCode.h"
#include "engine/input/MouseButton.h"

namespace engine
{

	// Toetsenbord en muis uitlezen vanuit gamecode, zoals Input in Unity (US03).
	//
	//     if (Input::GetKey(KeyCode::Right)) ...       // wordt ingehouden
	//     if (Input::GetKeyDown(KeyCode::Space)) ...   // is deze frame ingedrukt
	//     if (Input::GetKeyUp(KeyCode::Space)) ...     // is deze frame losgelaten
	class Input
	{
		public:
			static bool GetKey(KeyCode key);
			static bool GetKeyDown(KeyCode key);
			static bool GetKeyUp(KeyCode key);

			static bool GetMouseButton(MouseButton button);
			static bool GetMouseButtonDown(MouseButton button);
			static bool GetMouseButtonUp(MouseButton button);

			// Positie in pixels op het scherm (niet in de wereld).
			static Point GetMousePosition();

			// TODO(US03 Medium): acties zoals "Jump" in plaats van vaste toetsen, uit een configuratiebestand.
	};

} // namespace engine
