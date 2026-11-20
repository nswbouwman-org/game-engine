#pragma once

#include <array>
#include <cstddef>

#include <SFML/Graphics.hpp> // allowed: this file lives in engine/src

#include "facades/IInputFacade.h"

namespace engine
{

	// Reads input via SFML. Tracks per-key state this frame and last frame so we can
	// distinguish Held, Pressed, and Released.
	class InputFacade : public IInputFacade
	{
		public:
			// Receives the window from RenderFacade. This is the only place two facades
			// know each other; that is fine because both live in engine/src.
			explicit InputFacade(sf::RenderWindow& window);

			void Poll() override;
			bool IsCloseRequested() const override;

			bool IsKeyHeld(KeyCode key) const override;
			bool IsKeyPressed(KeyCode key) const override;
			bool IsKeyReleased(KeyCode key) const override;

			bool IsMouseButtonHeld(MouseButton button) const override;
			bool IsMouseButtonPressed(MouseButton button) const override;
			bool IsMouseButtonReleased(MouseButton button) const override;
			Point GetMousePosition() const override;

		private:
			static constexpr std::size_t KeyCount = static_cast<std::size_t>(KeyCode::Count);
			static constexpr std::size_t ButtonCount = static_cast<std::size_t>(MouseButton::Count);

			static KeyCode ToKeyCode(sf::Keyboard::Key key);
			static MouseButton ToMouseButton(sf::Mouse::Button button);

			sf::RenderWindow& m_window;
			bool m_isCloseRequested = false;

			std::array<bool, KeyCount> m_keys{};
			std::array<bool, KeyCount> m_previousKeys{};
			std::array<bool, ButtonCount> m_buttons{};
			std::array<bool, ButtonCount> m_previousButtons{};
			Point m_mousePosition;
	};

} // namespace engine