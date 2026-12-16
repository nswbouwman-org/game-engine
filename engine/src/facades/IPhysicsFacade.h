#pragma once

#include <cstddef>
#include <cstdint>

#include "engine/components/Collider.h"
#include "engine/components/Rigidbody.h"
#include "engine/core/Point.h"

namespace engine
{

	class GameObject;

	// A body in the physics world. The facade hands this out; 0 means "no body".
	using BodyHandle = std::uint32_t;
	constexpr BodyHandle NoBody = 0;

	// The shape of a body, in pixels. Built from a Collider.
	struct ShapeDescription
	{
			ColliderShape kind = ColliderShape::Box;
			Point offset;
			float width = 32.0f;  // box
			float height = 32.0f; // box
			float radius = 16.0f; // circle
			bool isTrigger = false;
			float friction = 0.4f;
			float restitution = 0.0f;
			std::uint32_t layer = PhysicsLayer::Default;
			std::uint32_t collidesWith = PhysicsLayer::All;
	};

	// Everything the physics library needs to know to create a body. Built from a Rigidbody and its Collider.
	struct BodyDescription
	{
			GameObject* owner = nullptr; // the position and rotation come from its Transform
			BodyType type = BodyType::Dynamic;
			float mass = 1.0f;
			float linearDamping = 0.0f;
			float angularDamping = 0.0f;
			float gravityScale = 1.0f;
			bool freezeRotation = false;
			bool isBullet = false;
			Point velocity;
			ShapeDescription shape;
	};

	struct RaycastResult
	{
			GameObject* object = nullptr;
			Point point;
			Point normal;
			float distance = 0.0f;
	};

	// Physics: bodies, collisions and queries (US14). PhysicsFacade implements this with Box2D.
	// Everything here is in pixels, so no library unit leaks out.
	class IPhysicsFacade
	{
		public:
			virtual ~IPhysicsFacade() = default;

			// One fixed simulation step. Engine calls this with a fixed timestep.
			// Pushes a CollisionEvent for every start and end of a collision or trigger overlap, and writes the
			// new position and rotation of dynamic and kinematic bodies back to their Transform.
			virtual void Step(float fixedDeltaTime) = 0;

			// NoBody when the description is not usable.
			virtual BodyHandle CreateBody(const BodyDescription& description) = 0;
			virtual void DestroyBody(BodyHandle body) = 0; // an unknown handle is ignored

			virtual void SetVelocity(BodyHandle body, Point velocity) = 0;
			virtual Point GetVelocity(BodyHandle body) const = 0;
			virtual void SetMass(BodyHandle body, float mass) = 0;
			virtual void SetBodyType(BodyHandle body, BodyType type) = 0;
			virtual void ApplyImpulse(BodyHandle body, Point impulse) = 0;

			virtual void SetGravity(Point gravity) = 0;

			// The closest collider on the ray (see Physics::Raycast). direction does not have to be normalized.
			virtual bool Raycast(Point origin, Point direction, float maxDistance, std::uint32_t layerMask,
				const GameObject* ignore, RaycastResult& result) const = 0;

			virtual std::size_t GetBodyCount() const = 0;
	};

} // namespace engine
