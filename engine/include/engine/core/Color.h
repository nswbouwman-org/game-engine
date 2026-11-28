#pragma once

namespace engine
{

	// Color with channels from 0 to 1, like Unity.
	// RenderFacade converts this to SFML's format.
	struct Color
	{
			float r = 1.0f;
			float g = 1.0f;
			float b = 1.0f;
			float a = 1.0f;
	};

} // namespace engine