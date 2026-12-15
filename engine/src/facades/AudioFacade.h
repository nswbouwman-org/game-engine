#pragma once

#include <array>
#include <cstddef>
#include <list>
#include <string>
#include <unordered_map>

#include <SFML/Audio.hpp>

#include "facades/IAudioFacade.h"

namespace engine
{

	class AudioFacade : public IAudioFacade
	{
		public:
			void PlayEffect(const std::string& path, float volume = 1.0f) override;

			void PlayMusic(const std::string& path, float volume = 1.0f) override;
			void PauseMusic() override;
			void ResumeMusic() override;
			void StopMusic() override;

			void SetMusicVolume(float volume) override;
			float GetMusicVolume() const override;
			void SetEffectsVolume(float volume) override;
			float GetEffectsVolume() const override;

			void SetCrossfadeDuration(float seconds) override;
			float GetCrossfadeDuration() const override;

			void Update(float unscaledDeltaTime) override;

		private:
			// A crossfade needs two tracks at once: the old one fades out while the new one fades in.
			struct MusicChannel
			{
					sf::Music music; // streamed from disk
					std::string path;
					float trackVolume = 1.0f; // the volume the scene asked for
					float fade = 0.0f;        // 0 silent .. 1 full, changes during a crossfade
					float fadeTarget = 0.0f;  // 1 = fading in, 0 = fading out
			};

			const sf::SoundBuffer* GetBuffer(const std::string& path);
			void ApplyVolume(MusicChannel& channel);
			bool IsPlaying(const MusicChannel& channel) const;

			// A SoundBuffer must outlive every Sound that uses it; hence the cache.
			// So every sound file is loaded once and then reused (US12 Medium).
			std::unordered_map<std::string, sf::SoundBuffer> m_buffers;

			// sf::Sound only plays while the object exists. std::list so a sound is not
			// moved when another is appended.
			std::list<sf::Sound> m_sounds;

			std::array<MusicChannel, 2> m_channels;
			std::size_t m_current = 0; // index of the track that is playing (or fading in)

			float m_musicVolume = 1.0f;
			float m_effectsVolume = 1.0f;
			float m_crossfadeDuration = 1.0f;
	};

} // namespace engine
