#pragma once

namespace engine
{

	// Custom keys so sf::Keyboard::Key never appears in the API.
	// InputFacade maps SFML keys to these values.
	// The list is intentionally compact; clang-format leaves it alone for that reason.
	// clang-format off
	enum class KeyCode
	{
		Unknown,
		A, B, C, D, E, F, G, H, I, J, K, L, M,
		N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
		Num0, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,
		Space, Enter, Escape, Tab, Backspace, Delete,
		Left, Right, Up, Down,
		LShift, LControl, LAlt,
		PageUp, PageDown, Home, End,
		F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,

		Count // always last: the number of keys
	};
	// clang-format on

} // namespace engine