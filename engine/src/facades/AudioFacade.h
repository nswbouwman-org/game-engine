#pragma once

#include <list>
#include <string>
#include <unordered_map>

#include <SFML/Audio.hpp> // allowed: this file lives in engine/src

#include "facades/IAudioFacade.h"

namespace engine
{

	class AudioFacade : public IAudioFacade
	{
		public:
			void PlayEffect(const std::string& path) override;
			void PlayMusic(const std::string& path) override;
			void PauseMusic() override;
			void ResumeMusic() override;
			void StopMusic() override;

		private:
			const sf::SoundBuffer* GetBuffer(const std::string& path);

			// A SoundBuffer must outlive every Sound that uses it; hence the cache.
			std::unordered_map<std::string, sf::SoundBuffer> m_buffers;

			// sf::Sound only plays while the object exists. std::list so a sound is not
			// moved when another is appended.
			std::list<sf::Sound> m_sounds;

			sf::Music m_music; // streamed from disk
	};

} // namespace engine