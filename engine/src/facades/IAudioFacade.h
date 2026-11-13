// Copyright (c) 2026 Team F
#pragma once

#include <string>

namespace engine
{

/**
 * Plays the music path stored on a level. Overlapping sound effects are a later story.
 */
class IAudioFacade
{
public:
	virtual ~IAudioFacade() = default;

	virtual void PlayMusic(const std::string& path) = 0;
	virtual void StopMusic() = 0;
};

}
