#pragma once

#include <string>

#include "engine/components/Component.h"
#include "engine/core/Color.h"

namespace engine
{

	// Tekent een afbeelding op de positie van het GameObject. Het draaipunt is het midden.
	class Sprite : public Component
	{
		public:
			std::string texturePath; // bijvoorbeeld "assets/sprites/player.png"
			Color tint{ 1.0f, 1.0f, 1.0f, 1.0f };

			// TODO(US09): een stuk van de texture tonen (textureRect), voor spritesheets.
			// TODO: tekenvolgorde (sortingOrder) als objecten over elkaar heen vallen.

			void OnRender() override;
	};

} // namespace engine
