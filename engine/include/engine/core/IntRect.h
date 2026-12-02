#pragma once

namespace engine
{

	// Integer rectangle in texture pixels. Used as a source region for spritesheets (US09).
	// width/height <= 0 means: use the full texture.
	struct IntRect
	{
			int x = 0;
			int y = 0;
			int width = 0;
			int height = 0;

			bool IsEmpty() const { return width <= 0 || height <= 0; }
	};

} // namespace engine
