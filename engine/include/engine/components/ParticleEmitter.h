#pragma once

#include "engine/components/Component.h"

namespace engine
{

	// Maakt een effect met deeltjes, zoals rook, vuur of een explosie (US101).
	class ParticleEmitter : public Component
	{
		public:
			// TODO(US101): spawn rate, levensduur, snelheid, richting, grootte en kleur.
			void Play();
			void Stop();
			void Emit(int count);

			void OnUpdate(float deltaTime) override;
			void OnRender() override;
	};

} // namespace engine
