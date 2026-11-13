#pragma once

namespace engine
{

	// Eigen toetsen, zodat sf::Keyboard::Key nooit in de API komt.
	// InputFacade zet de SFML-toetsen om naar deze waarden.
	// De lijst is bewust compact; clang-format laat hem daarom met rust.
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

		Count // altijd als laatste: het aantal toetsen
	};
	// clang-format on

} // namespace engine
