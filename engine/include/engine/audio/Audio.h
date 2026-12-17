#pragma once

#include <string>

namespace engine
{

	// Music and volume for game code (US12), next to the AudioSource component for sound effects.
	//
	// Music per scene: call SetMusic in Scene::OnLoad, or put "music" in the level file.
	// The engine starts the track of every scene it loads, with a crossfade from the previous track.
	//
	//     engine::Audio::PauseMusic();
	//     engine::Audio::ResumeMusic();
	//     engine::Audio::SetMusicVolume(0.6f);   // 0..1
	//     engine::Audio::SetEffectsVolume(0.8f); // 0..1
	//     engine::Audio::SetCrossfadeDuration(2.0f);
	class Audio
	{
		public:
			static void PlayMusic(const std::string& path, float volume = 1.0f);
			static void PauseMusic();
			static void ResumeMusic();
			static void StopMusic();

			static void SetMusicVolume(float volume);
			static float GetMusicVolume();
			static void SetEffectsVolume(float volume);
			static float GetEffectsVolume();

			// Seconds that one track takes to fade into the next. 0 switches at once.
			static void SetCrossfadeDuration(float seconds);
			static float GetCrossfadeDuration();
	};

} // namespace engine
