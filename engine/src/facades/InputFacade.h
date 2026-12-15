#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include <SFML/Graphics.hpp>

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
			void RequestClose() override;

			bool IsKeyHeld(KeyCode key) const override;
			bool IsKeyPressed(KeyCode key) const override;
			bool IsKeyReleased(KeyCode key) const override;

			bool IsMouseButtonHeld(MouseButton button) const override;
			bool IsMouseButtonPressed(MouseButton button) const override;
			bool IsMouseButtonReleased(MouseButton button) const override;
			Point GetMousePosition() const override;
			float GetMouseWheelDelta() const override;

			void AddKeyListener(IKeyListener* listener) override;
			void RemoveKeyListener(IKeyListener* listener) override;
			void AddMouseListener(IMouseListener* listener) override;
			void RemoveMouseListener(IMouseListener* listener) override;

		private:
			static constexpr std::size_t KeyCount = static_cast<std::size_t>(KeyCode::Count);
			static constexpr std::size_t ButtonCount = static_cast<std::size_t>(MouseButton::Count);

			static KeyCode ToKeyCode(sf::Keyboard::Key key);
			static MouseButton ToMouseButton(sf::Mouse::Button button);

			// Store the new state and notify listeners, but only on a real change.
			void SetKey(KeyCode key, bool isDown);
			void SetButton(MouseButton button, bool isDown);

			sf::RenderWindow& m_window;
			bool m_isCloseRequested = false;

			std::array<bool, KeyCount> m_keys{};
			std::array<bool, KeyCount> m_previousKeys{};
			std::array<bool, ButtonCount> m_buttons{};
			std::array<bool, ButtonCount> m_previousButtons{};
			Point m_mousePosition;
			float m_mouseWheelDelta = 0.0f;

			// Not the owner: listeners register and unregister themselves.
			std::vector<IKeyListener*> m_keyListeners;
			std::vector<IMouseListener*> m_mouseListeners;
	};

} // namespace engine
