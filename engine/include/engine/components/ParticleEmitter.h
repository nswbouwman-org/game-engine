#pragma once

#include "engine/components/Component.h"

namespace engine
{

	// Creates a particle effect, such as smoke, fire or an explosion (US101).
	class ParticleEmitter : public Component
	{
		public:
			// TODO(US101): spawn rate, lifetime, speed, direction, size and color.
			void Play();
			void Stop();
			void Emit(int count);

			void OnUpdate(float deltaTime) override;
			void OnRender() override;
	};

} // namespace engine