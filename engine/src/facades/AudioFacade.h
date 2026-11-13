// Copyright (c) 2026 Team F
#pragma once

#include <string>

#include <SFML/Audio.hpp>

#include "facades/IAudioFacade.h"

namespace engine
{

class AudioFacade : public IAudioFacade
{
public:
	void PlayMusic(const std::string& path) override;
	void StopMusic() override;

private:
	sf::Music music_;
};

}
