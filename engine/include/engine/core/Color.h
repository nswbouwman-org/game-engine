#pragma once

namespace engine
{

	// Kleur met kanalen van 0 tot 1, net als in Unity.
	// De RenderFacade rekent dit om naar het formaat van SFML.
	struct Color
	{
			float r = 1.0f;
			float g = 1.0f;
			float b = 1.0f;
			float a = 1.0f;
	};

} // namespace engine
