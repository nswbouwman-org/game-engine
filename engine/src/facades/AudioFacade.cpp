// Copyright (c) 2026 Team F
#include "facades/AudioFacade.h"

#include <exception>

#include "engine/core/Logger.h"

namespace engine
{

void AudioFacade::PlayMusic(const std::string& path)
{
	try
	{
		music_.stop();
		if (!music_.openFromFile(path))
		{
			Logger::LogError("Music not found: " + path);
			return;
		}
		music_.setLooping(true);
		music_.play();
	}
	catch (const std::exception& exception)
	{
		Logger::LogError(std::string("Music could not be played: ") + exception.what());
	}
}

void AudioFacade::StopMusic()
{
	music_.stop();
}

}
