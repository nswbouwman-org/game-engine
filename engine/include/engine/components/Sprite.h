#pragma once

#include <string>

#include "engine/components/Component.h"
#include "engine/core/Color.h"
#include "engine/core/IntRect.h"

namespace engine
{

	// Draws an image at the GameObject's position. The pivot is the center.
	class Sprite : public Component
	{
		public:
			std::string texturePath; // for example "assets/sprites/player.png"
			Color tint{ 1.0f, 1.0f, 1.0f, 1.0f };
			IntRect sourceRect{}; // empty = full texture; set by Animator for sheets (US09)
			int sortingOrder = 0; // lower is drawn first; the same value is then sorted by y

			void OnRender() override;
	};

} // namespace engine
