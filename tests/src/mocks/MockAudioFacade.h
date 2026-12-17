#pragma once

#include <string>
#include <vector>

#include "facades/IAudioFacade.h"

namespace test
{

	// Fake audio for unit tests: no SFML and no sound card. Remembers what was asked.
	class MockAudioFacade : public engine::IAudioFacade
	{
		public:
			std::vector<std::string> effects;
			std::vector<float> effectVolumes;
			std::vector<std::string> musicPlayed;
			std::string currentMusic;
			float currentMusicVolume = 0.0f;
			bool isMusicPaused = false;

			void PlayEffect(const std::string& path, float volume = 1.0f) override
			{
				effects.push_back(path);
				effectVolumes.push_back(volume);
			}

			void PlayMusic(const std::string& path, float volume = 1.0f) override
			{
				musicPlayed.push_back(path);
				currentMusic = path;
				currentMusicVolume = volume;
			}

			void PauseMusic() override { isMusicPaused = true; }
			void ResumeMusic() override { isMusicPaused = false; }
			void StopMusic() override { currentMusic.clear(); }

			void SetMusicVolume(float volume) override { m_musicVolume = volume; }
			float GetMusicVolume() const override { return m_musicVolume; }
			void SetEffectsVolume(float volume) override { m_effectsVolume = volume; }
			float GetEffectsVolume() const override { return m_effectsVolume; }

			void SetCrossfadeDuration(float seconds) override { m_crossfadeDuration = seconds; }
			float GetCrossfadeDuration() const override { return m_crossfadeDuration; }

			void Update(float /*unscaledDeltaTime*/) override {}

		private:
			float m_musicVolume = 1.0f;
			float m_effectsVolume = 1.0f;
			float m_crossfadeDuration = 1.0f;
	};

} // namespace test
