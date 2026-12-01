#pragma once

#include <optional>
#include <string_view>

#include "engine/input/KeyCode.h"
#include "engine/input/MouseButton.h"

namespace engine
{

	// Names of keys and mouse buttons, as they appear in the input configuration file (US03).
	//
	//     ToName(KeyCode::Space)           -> "Space"
	//     KeyCodeFromName("space")         -> KeyCode::Space   (case does not matter)
	//     MouseButtonFromName("MouseLeft") -> MouseButton::Left
	//
	// Useful for log messages and later for a menu to rebind keys (US03 Maximum).
	std::string_view ToName(KeyCode key);
	std::string_view ToName(MouseButton button);

	std::optional<KeyCode> KeyCodeFromName(std::string_view name);
	std::optional<MouseButton> MouseButtonFromName(std::string_view name);

} // namespace engine
