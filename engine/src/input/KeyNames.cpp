#include "engine/input/KeyNames.h"

#include <array>
#include <cctype>
#include <cstddef>
#include <utility>

namespace engine
{

	namespace
	{

		// One table for both directions (name -> key and key -> name).
		constexpr std::array<std::pair<KeyCode, std::string_view>, 67> KeyNameTable = { {
			{ KeyCode::A, "A" },
			{ KeyCode::B, "B" },
			{ KeyCode::C, "C" },
			{ KeyCode::D, "D" },
			{ KeyCode::E, "E" },
			{ KeyCode::F, "F" },
			{ KeyCode::G, "G" },
			{ KeyCode::H, "H" },
			{ KeyCode::I, "I" },
			{ KeyCode::J, "J" },
			{ KeyCode::K, "K" },
			{ KeyCode::L, "L" },
			{ KeyCode::M, "M" },
			{ KeyCode::N, "N" },
			{ KeyCode::O, "O" },
			{ KeyCode::P, "P" },
			{ KeyCode::Q, "Q" },
			{ KeyCode::R, "R" },
			{ KeyCode::S, "S" },
			{ KeyCode::T, "T" },
			{ KeyCode::U, "U" },
			{ KeyCode::V, "V" },
			{ KeyCode::W, "W" },
			{ KeyCode::X, "X" },
			{ KeyCode::Y, "Y" },
			{ KeyCode::Z, "Z" },
			{ KeyCode::Num0, "Num0" },
			{ KeyCode::Num1, "Num1" },
			{ KeyCode::Num2, "Num2" },
			{ KeyCode::Num3, "Num3" },
			{ KeyCode::Num4, "Num4" },
			{ KeyCode::Num5, "Num5" },
			{ KeyCode::Num6, "Num6" },
			{ KeyCode::Num7, "Num7" },
			{ KeyCode::Num8, "Num8" },
			{ KeyCode::Num9, "Num9" },
			{ KeyCode::Space, "Space" },
			{ KeyCode::Enter, "Enter" },
			{ KeyCode::Escape, "Escape" },
			{ KeyCode::Tab, "Tab" },
			{ KeyCode::Backspace, "Backspace" },
			{ KeyCode::Delete, "Delete" },
			{ KeyCode::Left, "Left" },
			{ KeyCode::Right, "Right" },
			{ KeyCode::Up, "Up" },
			{ KeyCode::Down, "Down" },
			{ KeyCode::LShift, "LShift" },
			{ KeyCode::RShift, "RShift" },
			{ KeyCode::LControl, "LControl" },
			{ KeyCode::LAlt, "LAlt" },
			{ KeyCode::PageUp, "PageUp" },
			{ KeyCode::PageDown, "PageDown" },
			{ KeyCode::Home, "Home" },
			{ KeyCode::End, "End" },
			{ KeyCode::F1, "F1" },
			{ KeyCode::F2, "F2" },
			{ KeyCode::F3, "F3" },
			{ KeyCode::F4, "F4" },
			{ KeyCode::F5, "F5" },
			{ KeyCode::F6, "F6" },
			{ KeyCode::F7, "F7" },
			{ KeyCode::F8, "F8" },
			{ KeyCode::F9, "F9" },
			{ KeyCode::F10, "F10" },
			{ KeyCode::F11, "F11" },
			{ KeyCode::F12, "F12" },
			{ KeyCode::Unknown, "Unknown" },
		} };

		constexpr std::array<std::pair<MouseButton, std::string_view>, 3> MouseNameTable = { {
			{ MouseButton::Left, "MouseLeft" },
			{ MouseButton::Right, "MouseRight" },
			{ MouseButton::Middle, "MouseMiddle" },
		} };

		bool EqualsIgnoreCase(std::string_view a, std::string_view b)
		{
			if (a.size() != b.size())
				return false;
			for (std::size_t i = 0; i < a.size(); ++i)
			{
				const auto lowerA = std::tolower(static_cast<unsigned char>(a[i]));
				const auto lowerB = std::tolower(static_cast<unsigned char>(b[i]));
				if (lowerA != lowerB)
					return false;
			}
			return true;
		}

	} // namespace

	std::string_view ToName(KeyCode key)
	{
		for (const auto& [code, name] : KeyNameTable)
		{
			if (code == key)
				return name;
		}
		return "Unknown";
	}

	std::string_view ToName(MouseButton button)
	{
		for (const auto& [code, name] : MouseNameTable)
		{
			if (code == button)
				return name;
		}
		return "Unknown";
	}

	std::optional<KeyCode> KeyCodeFromName(std::string_view name)
	{
		for (const auto& [code, keyName] : KeyNameTable)
		{
			if (code != KeyCode::Unknown && EqualsIgnoreCase(keyName, name))
				return code;
		}
		return std::nullopt;
	}

	std::optional<MouseButton> MouseButtonFromName(std::string_view name)
	{
		for (const auto& [code, buttonName] : MouseNameTable)
		{
			if (EqualsIgnoreCase(buttonName, name))
				return code;
		}
		return std::nullopt;
	}

} // namespace engine
