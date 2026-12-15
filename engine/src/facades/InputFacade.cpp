#include "facades/InputFacade.h"

#include "facades/LogicalScreen.h"

#include <algorithm>
#include <optional>

#include "engine/input/IKeyListener.h"
#include "engine/input/IMouseListener.h"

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
		// Current key state becomes "previous frame".
		m_previousKeys = m_keys;
		m_previousButtons = m_buttons;
		m_mouseWheelDelta = 0.0f;

		while (const std::optional<sf::Event> event = m_window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				m_isCloseRequested = true;
			}
			else if (const auto* pressed = event->getIf<sf::Event::KeyPressed>())
			{
				SetKey(ToKeyCode(pressed->code), true);
			}
			else if (const auto* released = event->getIf<sf::Event::KeyReleased>())
			{
				SetKey(ToKeyCode(released->code), false);
			}
			else if (const auto* down = event->getIf<sf::Event::MouseButtonPressed>())
			{
				m_mousePosition = { static_cast<float>(down->position.x), static_cast<float>(down->position.y) };
				SetButton(ToMouseButton(down->button), true);
			}
			else if (const auto* up = event->getIf<sf::Event::MouseButtonReleased>())
			{
				m_mousePosition = { static_cast<float>(up->position.x), static_cast<float>(up->position.y) };
				SetButton(ToMouseButton(up->button), false);
			}
			else if (const auto* moved = event->getIf<sf::Event::MouseMoved>())
			{
				m_mousePosition = { static_cast<float>(moved->position.x), static_cast<float>(moved->position.y) };

				// Copy: a listener may unregister itself while being notified.
				const Point logical = GetMousePosition();
				const std::vector<IMouseListener*> listeners = m_mouseListeners;
				for (IMouseListener* listener : listeners)
					listener->OnMouseMoved(logical);
			}
			else if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>())
			{
				m_mouseWheelDelta += wheel->delta;
			}
			else if (event->is<sf::Event::FocusLost>())
			{
				// Otherwise a key can stay "stuck" if released while another window is focused.
				m_keys.fill(false);
				m_buttons.fill(false);
			}
		}
	}

	bool InputFacade::IsCloseRequested() const
	{
		return m_isCloseRequested;
	}

	void InputFacade::RequestClose()
	{
		m_isCloseRequested = true;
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
		const sf::Vector2u size = m_window.getSize();
		return WindowToLogical(m_mousePosition, static_cast<float>(size.x), static_cast<float>(size.y));
	}

	float InputFacade::GetMouseWheelDelta() const
	{
		return m_mouseWheelDelta;
	}

	void InputFacade::SetKey(KeyCode key, bool isDown)
	{
		if (key == KeyCode::Unknown)
			return; // not a real key

		bool& state = m_keys[Index(key)];
		if (state == isDown)
			return; // SFML repeats KeyPressed while a key is held; only report real changes

		state = isDown;

		// Copy: a listener may unregister itself while being notified.
		const std::vector<IKeyListener*> listeners = m_keyListeners;
		for (IKeyListener* listener : listeners)
		{
			if (isDown)
				listener->OnKeyPressed(key);
			else
				listener->OnKeyReleased(key);
		}
	}

	void InputFacade::SetButton(MouseButton button, bool isDown)
	{
		bool& state = m_buttons[Index(button)];
		if (state == isDown)
			return;

		state = isDown;

		const std::vector<IMouseListener*> listeners = m_mouseListeners;
		for (IMouseListener* listener : listeners)
		{
			if (isDown)
				listener->OnMousePressed(button, m_mousePosition);
			else
				listener->OnMouseReleased(button, m_mousePosition);
		}
	}

	void InputFacade::AddKeyListener(IKeyListener* listener)
	{
		if (listener != nullptr &&
			std::find(m_keyListeners.begin(), m_keyListeners.end(), listener) == m_keyListeners.end())
			m_keyListeners.push_back(listener);
	}

	void InputFacade::RemoveKeyListener(IKeyListener* listener)
	{
		std::erase(m_keyListeners, listener);
	}

	void InputFacade::AddMouseListener(IMouseListener* listener)
	{
		if (listener != nullptr &&
			std::find(m_mouseListeners.begin(), m_mouseListeners.end(), listener) == m_mouseListeners.end())
			m_mouseListeners.push_back(listener);
	}

	void InputFacade::RemoveMouseListener(IMouseListener* listener)
	{
		std::erase(m_mouseListeners, listener);
	}

	KeyCode InputFacade::ToKeyCode(sf::Keyboard::Key key)
	{
		using Key = sf::Keyboard::Key;

		// Letters and digits use the same order in both enums, so we can offset.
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
		case Key::RShift: return KeyCode::RShift;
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
