#pragma once

#include <string>

#include "engine/components/Component.h"

namespace engine
{

	// Plays animations from a spritesheet by swapping the Sprite's texture region
	// on the same GameObject (US09).
	class Animator : public Component
	{
		public:
			// TODO(US09): add animations (name, frames, framerate, loop or play once).
			void Play(const std::string& animationName);
			void Stop();

			// TODO(US09 Medium): state machine with transitions, load animations from a file.
	};

} // namespace engine