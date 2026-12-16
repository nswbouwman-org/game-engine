#pragma once

#include <cstdint>

#include "engine/components/Component.h"
#include "engine/core/Point.h"

namespace engine
{

	// Collision layers (US14 Medium). A layer is one bit of a 32-bit number, so you can combine them:
	//
	//     constexpr std::uint32_t Wall = engine::PhysicsLayer::Default;
	//     constexpr std::uint32_t Player = 1u << 1;
	//     constexpr std::uint32_t Enemy = 1u << 2;
	//
	//     playerCollider->layer = Player;
	//     playerCollider->collidesWith = Wall | Enemy; // the player ignores everything else
	//
	// Two colliders only touch when each one's layer is in the other one's collidesWith.
	namespace PhysicsLayer
	{
		constexpr std::uint32_t Default = 1u << 0;
		constexpr std::uint32_t All = 0xFFFFFFFFu;
	} // namespace PhysicsLayer

	enum class ColliderShape
	{
		Box,
		Circle,
	};

	// Base class for an object's physics shape (US14). Use BoxCollider or CircleCollider.
	//
	// - Together with a Rigidbody the collider takes part in physics as a moving (or kinematic) object.
	// - Without a Rigidbody it is a static obstacle, like a wall.
	// - A trigger does not collide. It only reports that something enters or leaves it (CollisionEvent::isTrigger).
	//
	// The properties are read once, when the object starts (OnStart). Set them before the first frame.
	// One collider per GameObject.
	class Collider : public Component
	{
		public:
			Point offset;                                   // relative to the center of the GameObject, in pixels
			bool isTrigger = false;                         // detection without collision
			float friction = 0.4f;                          // 0 is ice, 1 is rubber on concrete
			float restitution = 0.0f;                       // bounciness: 0 no bounce, 1 a perfect bounce
			std::uint32_t layer = PhysicsLayer::Default;    // which layer this collider is on
			std::uint32_t collidesWith = PhysicsLayer::All; // which layers it collides with

			virtual ColliderShape GetShape() const = 0;

			void OnStart() override;
			void OnRender() override; // debug view of the collider (F2)
			void OnDestroy() override;

		protected:
			Collider() = default; // abstract: create a BoxCollider or CircleCollider

		private:
			friend class Rigidbody; // a Rigidbody that starts later takes over the body of a collider without one

			void ReleaseStaticBody();

			std::uint32_t m_staticBody = 0; // body of a collider without Rigidbody. 0 = none
	};

} // namespace engine
