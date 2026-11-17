#pragma once

#include "engine/core/Color.h"
#include "engine/world/GameObject.h"

namespace engine
{

	// Het beeld op de wereld. Het midden van het scherm staat op de wereldpositie van de camera.
	// Hang de camera onder de speler (SetParent) om hem te laten volgen.
	class Camera : public GameObject
	{
		public:
			Color backgroundColor{ 0.0f, 0.0f, 0.0f, 1.0f };
			float zoom = 1.0f; // 2 = twee keer zo dichtbij
	};

} // namespace engine
