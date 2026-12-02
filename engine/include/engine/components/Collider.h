#pragma once

#include "engine/components/Component.h"
#include "engine/core/Point.h"

namespace engine
{

	// Base class for an object's physics shape (US14).
	// Use BoxCollider or CircleCollider.
	class Collider : public Component
	{
		public:
			Point offset;           // relative to the center of the GameObject
			bool isTrigger = false; // TODO(US14 Medium): detection without collision

		protected:
			Collider() = default; // abstract: create a BoxCollider or CircleCollider
	};

} // namespace engine