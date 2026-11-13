// Copyright (c) 2026 Team F
#include "facades/InputFacade.h"

namespace engine
{
namespace
{

sf::Keyboard::Key ToSfmlKey(KeyCode key)
{
	switch (key)
	{
	case KeyCode::A: return sf::Keyboard::Key::A;
	case KeyCode::B: return sf::Keyboard::Key::B;
	case KeyCode::C: return sf::Keyboard::Key::C;
	case KeyCode::D: return sf::Keyboard::Key::D;
	case KeyCode::E: return sf::Keyboard::Key::E;
	case KeyCode::F: return sf::Keyboard::Key::F;
	case KeyCode::G: return sf::Keyboard::Key::G;
	case KeyCode::H: return sf::Keyboard::Key::H;
	case KeyCode::I: return sf::Keyboard::Key::I;
	case KeyCode::J: return sf::Keyboard::Key::J;
	case KeyCode::K: return sf::Keyboard::Key::K;
	case KeyCode::L: return sf::Keyboard::Key::L;
	case KeyCode::M: return sf::Keyboard::Key::M;
	case KeyCode::N: return sf::Keyboard::Key::N;
	case KeyCode::O: return sf::Keyboard::Key::O;
	case KeyCode::P: return sf::Keyboard::Key::P;
	case KeyCode::Q: return sf::Keyboard::Key::Q;
	case KeyCode::R: return sf::Keyboard::Key::R;
	case KeyCode::S: return sf::Keyboard::Key::S;
	case KeyCode::T: return sf::Keyboard::Key::T;
	case KeyCode::U: return sf::Keyboard::Key::U;
	case KeyCode::V: return sf::Keyboard::Key::V;
	case KeyCode::W: return sf::Keyboard::Key::W;
	case KeyCode::X: return sf::Keyboard::Key::X;
	case KeyCode::Y: return sf::Keyboard::Key::Y;
	case KeyCode::Z: return sf::Keyboard::Key::Z;
	case KeyCode::Up: return sf::Keyboard::Key::Up;
	case KeyCode::Down: return sf::Keyboard::Key::Down;
	case KeyCode::Left: return sf::Keyboard::Key::Left;
	case KeyCode::Right: return sf::Keyboard::Key::Right;
	case KeyCode::Escape: return sf::Keyboard::Key::Escape;
	case KeyCode::Space: return sf::Keyboard::Key::Space;
	case KeyCode::Unknown: return sf::Keyboard::Key::Unknown;
	default: return sf::Keyboard::Key::Unknown;
	}
}

}

InputFacade::InputFacade(sf::RenderWindow& window)
	: window_(window)
{
}

void InputFacade::Poll()
{
	while (const std::optional<sf::Event> event = window_.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
			is_close_requested_ = true;
	}
}

bool InputFacade::GetKey(KeyCode key) const
{
	const sf::Keyboard::Key sfml_key = ToSfmlKey(key);
	if (sfml_key == sf::Keyboard::Key::Unknown)
		return false;
	return sf::Keyboard::isKeyPressed(sfml_key);
}

bool InputFacade::IsCloseRequested() const
{
	return is_close_requested_;
}

}
