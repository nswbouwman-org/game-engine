#pragma once

#include "engine/components/BoxCollider.h"
#include "engine/components/CircleCollider.h"
#include "engine/components/Collider.h"
#include "facades/IPhysicsFacade.h"

namespace engine
{

	// Copies the properties of a Collider into the description the physics facade understands.
	inline ShapeDescription DescribeShape(const Collider& collider)
	{
		ShapeDescription shape;
		shape.kind = collider.GetShape();
		shape.offset = collider.offset;
		shape.isTrigger = collider.isTrigger;
		shape.friction = collider.friction;
		shape.restitution = collider.restitution;
		shape.layer = collider.layer;
		shape.collidesWith = collider.collidesWith;

		if (const auto* box = dynamic_cast<const BoxCollider*>(&collider))
		{
			shape.width = box->width;
			shape.height = box->height;
		}
		else if (const auto* circle = dynamic_cast<const CircleCollider*>(&collider))
		{
			shape.radius = circle->radius;
		}
		return shape;
	}

} // namespace engine
