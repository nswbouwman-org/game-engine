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
			float volume = 1.0f; // 0..1, multiplied by the effects volume (US12 Medium)

			void Play();
	};

} // namespace engine
