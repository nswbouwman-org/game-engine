#pragma once

#include "engine/components/Component.h"
#include "engine/core/Point.h"

namespace engine
{

	// Basisklasse voor de vorm van een object in physics (US14).
	// Gebruik BoxCollider of CircleCollider.
	class Collider : public Component
	{
		public:
			Point offset;           // ten opzichte van het midden van het GameObject
			bool isTrigger = false; // TODO(US14 Medium): detectie zonder botsing

		protected:
			Collider() = default; // abstract: maak een BoxCollider of CircleCollider
	};

} // namespace engine
