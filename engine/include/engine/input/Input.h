#pragma once

#include <string>

#include "engine/core/Point.h"
#include "engine/input/KeyCode.h"
#include "engine/input/MouseButton.h"

namespace engine
{

	class IKeyListener;
	class IMouseListener;

	// Read keyboard and mouse from game code, like Input in Unity (US03).
	//
	// Fixed keys:
	//     if (Input::GetKey(KeyCode::Right)) ...       // held down
	//     if (Input::GetKeyDown(KeyCode::Space)) ...   // pressed this frame
	//     if (Input::GetKeyUp(KeyCode::Space)) ...     // released this frame
	//
	// Actions (recommended): the keys are in a configuration file, not in the code.
	//     Input::LoadActions("assets/input.json");     // once, e.g. in main
	//     if (Input::GetActionDown("Jump")) ...
	//
	// Input events: implement IKeyListener or IMouseListener and register.
	// In a BehaviourScript, use ListenToKeys() / ListenToMouse(); unregistering is then automatic.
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

			// Mouse-wheel notches this frame (positive = scroll up / away from user).
			static float GetMouseWheelDelta();

			// Closes the window at the end of the frame, the same as the window's close button.
			static void RequestQuit();

			// ----- Actions (US03 Medium) -----

			// Reads the action -> keys mapping from a JSON file. On error: log message, no crash.
			[[nodiscard]] static bool LoadActions(const std::string& path);

			static bool GetAction(const std::string& action);     // one of its keys is held down
			static bool GetActionDown(const std::string& action); // the action started this frame
			static bool GetActionUp(const std::string& action);   // the action stopped this frame

			// ----- Input events (US03 Medium) -----

			// A listener must unregister itself before it is destroyed.
			static void AddKeyListener(IKeyListener* listener);
			static void RemoveKeyListener(IKeyListener* listener);
			static void AddMouseListener(IMouseListener* listener);
			static void RemoveMouseListener(IMouseListener* listener);
	};

} // namespace engine
