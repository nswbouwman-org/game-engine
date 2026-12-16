#pragma once

#include <string>

namespace engine
{

	class IAudioFacade
	{
		public:
			virtual ~IAudioFacade() = default;

			// Sound effect, fire and forget. Plays over the music. volume is 0..1 for this sound.
			virtual void PlayEffect(const std::string& path, float volume = 1.0f) = 0;

			// Music: one track at a time, looping. volume is 0..1 for this track.
			// Another track fades in while the old one fades out (crossfade). The same track keeps playing.
			virtual void PlayMusic(const std::string& path, float volume = 1.0f) = 0;
			virtual void PauseMusic() = 0;
			virtual void ResumeMusic() = 0;
			virtual void StopMusic() = 0; // fades out

			// Separate volumes for music and effects, 0..1 (US12 Medium).
			virtual void SetMusicVolume(float volume) = 0;
			virtual float GetMusicVolume() const = 0;
			virtual void SetEffectsVolume(float volume) = 0;
			virtual float GetEffectsVolume() const = 0;

			// How many seconds a crossfade takes (US12 Medium). 0 switches at once.
			virtual void SetCrossfadeDuration(float seconds) = 0;
			virtual float GetCrossfadeDuration() const = 0;

			// Engine calls this once per frame with the real frame time, for the fades.
			virtual void Update(float unscaledDeltaTime) = 0;
	};

} // namespace engine
