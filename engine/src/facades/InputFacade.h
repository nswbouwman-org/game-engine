#pragma once

#include <array>
#include <cstddef>

#include <SFML/Graphics.hpp> // mag: dit bestand staat in engine/src

#include "facades/IInputFacade.h"

namespace engine
{

	// Leest input via SFML. Houdt per toets bij of hij nu en vorige frame ingedrukt was,
	// zodat we Held, Pressed en Released kunnen onderscheiden.
	class InputFacade : public IInputFacade
	{
		public:
			// Krijgt het venster van RenderFacade. Dit is de enige plek waar twee facades
			// elkaar kennen; dat mag, omdat beide in engine/src staan.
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
