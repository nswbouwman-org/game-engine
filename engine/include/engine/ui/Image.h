#pragma once

#include <string>

#include "engine/core/Color.h"
#include "engine/core/IntRect.h"
#include "engine/core/Point.h"
#include "engine/ui/UIObject.h"

namespace engine
{

	// A picture in screen space. Unlike a world Sprite, it follows the window anchor,
	// so it stays put when the window is resized.
	class Image : public UIObject
	{
		public:
			std::string texturePath;
			IntRect sourceRect{};

			// Pixel size of the drawn region. Used to scale the texture up to width and height.
			// For a full texture this is the file size. For a source rect it is that rect's size.
			Point textureSize{ 1.0f, 1.0f };

			Color tint{ 1.0f, 1.0f, 1.0f, 1.0f };

			// Stretch the picture over the whole window. width and height are ignored.
			bool coverWindow = false;

		protected:
			void RenderSelf() override;
	};

} // namespace engine
