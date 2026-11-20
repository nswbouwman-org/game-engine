#pragma once

#include <string>

#include "engine/components/Component.h"

namespace engine
{

	// Plays a sound effect, fire and forget (US12).
	//
	//     auto* audio = player->AddComponent<engine::AudioSource>();
	//     audio->clip = "assets/audio/jump.wav";
	//     audio->Play();
	class AudioSource : public Component
	{
		public:
			std::string clip;

			void Play();

			// TODO(US12 Medium): volume. TODO(US12 Maximum): left/right pan and distance to the player.
	};

} // namespace engine