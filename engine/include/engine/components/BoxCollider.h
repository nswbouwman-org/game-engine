#pragma once

#include "engine/components/Collider.h"

namespace engine
{

	class BoxCollider : public Collider
	{
		public:
			float width = 32.0f;  // pixels
			float height = 32.0f; // pixels

			ColliderShape GetShape() const override { return ColliderShape::Box; }
	};

} // namespace engine
