#pragma once

#include "engine/components/Component.h"

namespace engine
{

	// Berekende animatie: verandert positie, rotatie of schaal van een beginwaarde
	// naar een eindwaarde in een bepaalde tijd (US10).
	class Tween : public Component
	{
		public:
			// TODO(US10): MoveTo / RotateTo / ScaleTo met duur en easing (lineair, ease-in-out).
			// TODO(US10 Medium): achter elkaar, tegelijk, vertraging, herhaling, actie na afloop.
			void OnUpdate(float deltaTime) override;
	};

} // namespace engine
