#pragma once

#include "engine/input/KeyCode.h"

namespace engine
{

	// Implement this to receive a callback on a key press (US03 Medium).
	// Register with Input::Add...Listener(this), or in a BehaviourScript with ListenToKeys() / ListenToMouse().
	class IKeyListener
	{
		public:
			virtual ~IKeyListener() = default;
			virtual void OnKeyPressed(KeyCode key) = 0;
			virtual void OnKeyReleased(KeyCode key) = 0;
	};

} // namespace engine
