// Copyright (c) 2026 Team F
#pragma once

#include <SFML/Graphics.hpp>

#include "facades/IInputFacade.h"

namespace engine
{

class InputFacade : public IInputFacade
{
public:
	explicit InputFacade(sf::RenderWindow& window);

	void Poll() override;
	bool GetKey(KeyCode key) const override;
	bool IsCloseRequested() const override;

private:
	sf::RenderWindow& window_;
	bool is_close_requested_ = false;
};

}
