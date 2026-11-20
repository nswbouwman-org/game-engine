#pragma once

#include "engine/core/Point.h"
#include "engine/input/KeyCode.h"
#include "engine/input/MouseButton.h"

namespace engine
{

	// Read keyboard and mouse from game code, like Input in Unity (US03).
	//
	//     if (Input::GetKey(KeyCode::Right)) ...       // held down
	//     if (Input::GetKeyDown(KeyCode::Space)) ...   // pressed this frame
	//     if (Input::GetKeyUp(KeyCode::Space)) ...     // released this frame
	class Input
	{
		public:
			static bool GetKey(KeyCode key);
			static bool GetKeyDown(KeyCode key);
			static bool GetKeyUp(KeyCode key);

			static bool GetMouseButton(MouseButton button);
			static bool GetMouseButtonDown(MouseButton button);
			static bool GetMouseButtonUp(MouseButton button);

			// Position in screen pixels (not in the world).
			static Point GetMousePosition();

			// TODO(US03 Medium): actions such as "Jump" instead of fixed keys, from a configuration file.
	};

} // namespace engine