#pragma once

#include <string>

#include "engine/components/Component.h"

namespace engine
{

	// Speelt animaties uit een spritesheet af door het stuk van de texture
	// van de Sprite op hetzelfde GameObject te wisselen (US09).
	class Animator : public Component
	{
		public:
			// TODO(US09): animaties toevoegen (naam, frames, framerate, herhalen of eenmalig).
			void Play(const std::string& animationName);
			void Stop();

			// TODO(US09 Medium): state machine met overgangen, animaties laden uit een bestand.
	};

} // namespace engine
