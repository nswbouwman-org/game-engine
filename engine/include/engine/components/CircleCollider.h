#pragma once

#include "engine/components/Collider.h"

namespace engine
{

	class CircleCollider : public Collider
	{
		public:
			float radius = 16.0f; // pixels

			ColliderShape GetShape() const override { return ColliderShape::Circle; }
	};

} // namespace engine
