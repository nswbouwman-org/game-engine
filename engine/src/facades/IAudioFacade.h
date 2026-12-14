#pragma once

#include <string>

namespace engine
{

	class IAudioFacade
	{
		public:
			virtual ~IAudioFacade() = default;

			// Sound effect, fire and forget. Plays over the music.
			virtual void PlayEffect(const std::string& path) = 0;

			// Music: one track at a time, looping. volume is 0..1.
			virtual void PlayMusic(const std::string& path, float volume = 1.0f) = 0;
			virtual void PauseMusic() = 0;
			virtual void ResumeMusic() = 0;
			virtual void StopMusic() = 0;

			// TODO(US12 Medium): music and effect volume, crossfade between tracks.
	};

} // namespace engine