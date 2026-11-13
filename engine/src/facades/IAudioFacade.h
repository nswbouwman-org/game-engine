#pragma once

#include <string>

namespace engine
{

	class IAudioFacade
	{
		public:
			virtual ~IAudioFacade() = default;

			// Geluidseffect, fire and forget. Speelt over de muziek heen.
			virtual void PlayEffect(const std::string& path) = 0;

			// Muziek: één nummer tegelijk, herhaalt.
			virtual void PlayMusic(const std::string& path) = 0;
			virtual void PauseMusic() = 0;
			virtual void ResumeMusic() = 0;
			virtual void StopMusic() = 0;

			// TODO(US12 Medium): volume voor muziek en effecten, overgang tussen nummers.
	};

} // namespace engine
