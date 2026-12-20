#pragma once

#include <cstdint>

#include "engine/components/Collider.h"
#include "engine/core/Point.h"

namespace engine
{

	class GameObject;

	// What a raycast found.
	struct RaycastHit
	{
			GameObject* object = nullptr; // the object that was hit
			Point point;                  // where the ray hit it, in world pixels
			Point normal;                 // the direction the surface faces, length 1
			float distance = 0.0f;        // from the origin to the point, in pixels
	};

	// Questions you can ask the physics world (US14).
	// Colliders and Rigidbodies do the rest; see Collider.h and Rigidbody.h.
	class Physics
	{
		public:
			// Gravity in pixels per second squared. Default is (0, 0): a top-down game has no gravity.
			// A side-view game uses for example { 0.0f, 900.0f }. y increases downward.
			static void SetGravity(Point gravity);

			// Shoots a ray from origin in direction (any length, not 0) and reports the first collider it hits
			// within maxDistance pixels. Returns false when the ray hits nothing.
			//
			// - layerMask: only colliders on one of these layers are hit (see PhysicsLayer).
			// - ignore: this object is skipped, for example the NPC that shoots the ray itself.
			// - Triggers are never hit.
			//
			//     engine::RaycastHit hit;
			//     if (engine::Physics::Raycast(npcPosition, toPlayer, 300.0f, hit) && hit.object == player)
			//         ; // the NPC sees the player
			static bool Raycast(Point origin, Point direction, float maxDistance, RaycastHit& hit,
				std::uint32_t layerMask = PhysicsLayer::All, const GameObject* ignore = nullptr);
	};

} // namespace engine
