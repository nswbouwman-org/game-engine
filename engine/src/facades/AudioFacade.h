#pragma once

#include <list>
#include <string>
#include <unordered_map>

#include <SFML/Audio.hpp> // mag: dit bestand staat in engine/src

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

			// Een SoundBuffer moet langer bestaan dan elke Sound die hem gebruikt: daarom een cache.
			std::unordered_map<std::string, sf::SoundBuffer> m_buffers;

			// Een sf::Sound speelt alleen zolang het object bestaat. std::list, zodat een
			// sound niet verplaatst wordt als er een bij komt.
			std::list<sf::Sound> m_sounds;

			sf::Music m_music; // wordt gestreamd vanaf schijf
	};

} // namespace engine
