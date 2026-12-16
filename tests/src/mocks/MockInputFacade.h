#pragma once

#include <algorithm>
#include <set>
#include <vector>

#include <engine/input/IKeyListener.h>
#include <engine/input/IMouseListener.h>

#include "facades/IInputFacade.h"

namespace test
{

	// Fake keyboard and mouse for unit tests: no window, no SFML.
	// Press/Release change the state of this frame, NextFrame plays the role of Poll().
	class MockInputFacade : public engine::IInputFacade
	{
		public:
			void Press(engine::KeyCode key)
			{
				m_keys.insert(key);
				const std::vector<engine::IKeyListener*> listeners = keyListeners;
				for (engine::IKeyListener* listener : listeners)
					listener->OnKeyPressed(key);
			}

			void Release(engine::KeyCode key)
			{
				m_keys.erase(key);
				const std::vector<engine::IKeyListener*> listeners = keyListeners;
				for (engine::IKeyListener* listener : listeners)
					listener->OnKeyReleased(key);
			}

			void Press(engine::MouseButton button) { m_buttons.insert(button); }
			void Release(engine::MouseButton button) { m_buttons.erase(button); }

			// What is down now becomes "last frame".
			void NextFrame()
			{
				m_previousKeys = m_keys;
				m_previousButtons = m_buttons;
			}

			void Poll() override { NextFrame(); }
			bool IsCloseRequested() const override { return closeRequested; }
			void RequestClose() override { closeRequested = true; }

			bool IsKeyHeld(engine::KeyCode key) const override { return m_keys.contains(key); }
			bool IsKeyPressed(engine::KeyCode key) const override
			{
				return m_keys.contains(key) && !m_previousKeys.contains(key);
			}
			bool IsKeyReleased(engine::KeyCode key) const override
			{
				return !m_keys.contains(key) && m_previousKeys.contains(key);
			}

			bool IsMouseButtonHeld(engine::MouseButton button) const override { return m_buttons.contains(button); }
			bool IsMouseButtonPressed(engine::MouseButton button) const override
			{
				return m_buttons.contains(button) && !m_previousButtons.contains(button);
			}
			bool IsMouseButtonReleased(engine::MouseButton button) const override
			{
				return !m_buttons.contains(button) && m_previousButtons.contains(button);
			}
			engine::Point GetMousePosition() const override { return mousePosition; }
			float GetMouseWheelDelta() const override { return mouseWheelDelta; }

			void AddKeyListener(engine::IKeyListener* listener) override { keyListeners.push_back(listener); }
			void RemoveKeyListener(engine::IKeyListener* listener) override { std::erase(keyListeners, listener); }
			void AddMouseListener(engine::IMouseListener* listener) override { mouseListeners.push_back(listener); }
			void RemoveMouseListener(engine::IMouseListener* listener) override
			{
				std::erase(mouseListeners, listener);
			}

			bool closeRequested = false;
			engine::Point mousePosition;
			float mouseWheelDelta = 0.0f;
			std::vector<engine::IKeyListener*> keyListeners;
			std::vector<engine::IMouseListener*> mouseListeners;

		private:
			std::set<engine::KeyCode> m_keys;
			std::set<engine::KeyCode> m_previousKeys;
			std::set<engine::MouseButton> m_buttons;
			std::set<engine::MouseButton> m_previousButtons;
	};

} // namespace test
