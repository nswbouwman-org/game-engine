#pragma once

#include "engine/world/GameObject.h"

namespace engine
{

	// Basisklasse voor HUD en menu's (US08). UI-objecten staan vast op het scherm,
	// bewegen niet mee met de camera en worden altijd boven de wereld getekend.
	// De positie in de Transform is in schermpixels.
	class UIObject : public GameObject
	{
		public:
			float width = 0.0f;
			float height = 0.0f;

			// TODO(US08 Medium): anker (hoek of midden van het scherm).
	};

} // namespace engine
