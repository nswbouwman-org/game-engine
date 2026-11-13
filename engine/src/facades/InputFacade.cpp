#include "facades/InputFacade.h"

#include <optional>

namespace engine
{

	namespace
	{

		std::size_t Index(KeyCode key)
		{
			return static_cast<std::size_t>(key);
		}

		std::size_t Index(MouseButton button)
		{
			return static_cast<std::size_t>(button);
		}

	} // namespace

	InputFacade::InputFacade(sf::RenderWindow& window)
		: m_window(window)
	{
	}

	void InputFacade::Poll()
	{
		// Wat nu ingedrukt is, wordt "vorige frame".
		m_previousKeys = m_keys;
		m_previousButtons = m_buttons;

		while (const std::optional<sf::Event> event = m_window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				m_isCloseRequested = true;
			}
			else if (const auto* pressed = event->getIf<sf::Event::KeyPressed>())
			{
				m_keys[Index(ToKeyCode(pressed->code))] = true;
			}
			else if (const auto* released = event->getIf<sf::Event::KeyReleased>())
			{
				m_keys[Index(ToKeyCode(released->code))] = false;
			}
			else if (const auto* down = event->getIf<sf::Event::MouseButtonPressed>())
			{
				m_buttons[Index(ToMouseButton(down->button))] = true;
			}
			else if (const auto* up = event->getIf<sf::Event::MouseButtonReleased>())
			{
				m_buttons[Index(ToMouseButton(up->button))] = false;
			}
			else if (const auto* moved = event->getIf<sf::Event::MouseMoved>())
			{
				m_mousePosition = { static_cast<float>(moved->position.x), static_cast<float>(moved->position.y) };
			}
			else if (event->is<sf::Event::FocusLost>())
			{
				// Anders blijft een toets "hangen" als je hem loslaat in een ander venster.
				m_keys.fill(false);
				m_buttons.fill(false);
			}
		}

		// Unknown is geen echte toets.
		m_keys[Index(KeyCode::Unknown)] = false;
	}

	bool InputFacade::IsCloseRequested() const
	{
		return m_isCloseRequested;
	}

	bool InputFacade::IsKeyHeld(KeyCode key) const
	{
		return m_keys[Index(key)];
	}

	bool InputFacade::IsKeyPressed(KeyCode key) const
	{
		return m_keys[Index(key)] && !m_previousKeys[Index(key)];
	}

	bool InputFacade::IsKeyReleased(KeyCode key) const
	{
		return !m_keys[Index(key)] && m_previousKeys[Index(key)];
	}

	bool InputFacade::IsMouseButtonHeld(MouseButton button) const
	{
		return m_buttons[Index(button)];
	}

	bool InputFacade::IsMouseButtonPressed(MouseButton button) const
	{
		return m_buttons[Index(button)] && !m_previousButtons[Index(button)];
	}

	bool InputFacade::IsMouseButtonReleased(MouseButton button) const
	{
		return !m_buttons[Index(button)] && m_previousButtons[Index(button)];
	}

	Point InputFacade::GetMousePosition() const
	{
		return m_mousePosition;
	}

	KeyCode InputFacade::ToKeyCode(sf::Keyboard::Key key)
	{
		using Key = sf::Keyboard::Key;

		// Letters en cijfers staan in beide enums op volgorde, dus die kunnen we optellen.
		if (key >= Key::A && key <= Key::Z)
			return static_cast<KeyCode>(
				static_cast<int>(KeyCode::A) + (static_cast<int>(key) - static_cast<int>(Key::A)));
		if (key >= Key::Num0 && key <= Key::Num9)
			return static_cast<KeyCode>(
				static_cast<int>(KeyCode::Num0) + (static_cast<int>(key) - static_cast<int>(Key::Num0)));
		if (key >= Key::F1 && key <= Key::F12)
			return static_cast<KeyCode>(
				static_cast<int>(KeyCode::F1) + (static_cast<int>(key) - static_cast<int>(Key::F1)));

		switch (key)
		{
		case Key::Space: return KeyCode::Space;
		case Key::Enter: return KeyCode::Enter;
		case Key::Escape: return KeyCode::Escape;
		case Key::Tab: return KeyCode::Tab;
		case Key::Backspace: return KeyCode::Backspace;
		case Key::Delete: return KeyCode::Delete;
		case Key::Left: return KeyCode::Left;
		case Key::Right: return KeyCode::Right;
		case Key::Up: return KeyCode::Up;
		case Key::Down: return KeyCode::Down;
		case Key::LShift: return KeyCode::LShift;
		case Key::LControl: return KeyCode::LControl;
		case Key::LAlt: return KeyCode::LAlt;
		case Key::PageUp: return KeyCode::PageUp;
		case Key::PageDown: return KeyCode::PageDown;
		case Key::Home: return KeyCode::Home;
		case Key::End: return KeyCode::End;
		default: return KeyCode::Unknown;
		}
	}

	MouseButton InputFacade::ToMouseButton(sf::Mouse::Button button)
	{
		switch (button)
		{
		case sf::Mouse::Button::Right: return MouseButton::Right;
		case sf::Mouse::Button::Middle: return MouseButton::Middle;
		default: return MouseButton::Left;
		}
	}

} // namespace engine
