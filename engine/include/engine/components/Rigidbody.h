#pragma once

#include <cstdint>

#include "engine/components/Component.h"
#include "engine/core/Point.h"

namespace engine
{

	enum class BodyType
	{
		Static,    // walls: never move
		Dynamic,   // move and collide
		Kinematic, // moved from code, not pushed by forces
	};

	// Lets a GameObject participate in physics (US14). Works together with a Collider on the same GameObject:
	//
	//     auto* crate = scene.CreateGameObject("Crate");
	//     crate->AddComponent<engine::BoxCollider>();
	//     auto* body = crate->AddComponent<engine::Rigidbody>();
	//     body->mass = 5.0f;
	//     body->SetVelocity({ 100.0f, 0.0f });
	//
	// - Dynamic: pushed by collisions, by impulses and by gravity. Mass and velocity decide what happens in a collision.
	// - Kinematic: you move it with SetVelocity or by changing the Transform. It pushes dynamic bodies, but nothing pushes it.
	// - Static: never moves. You do not need a Rigidbody for a wall: a Collider alone is static.
	//
	// The engine moves the Transform of dynamic and kinematic objects after every physics step.
	// Units: pixels, pixels per second, mass in kg (a 32x32 pixel box of mass 1 is one cubic meter of water).
	//
	// bodyType, mass, linearDamping, angularDamping, gravityScale, freezeRotation and isBullet are read when the
	// object starts. Change them later with SetBodyType and SetMass.
	class Rigidbody : public Component
	{
		public:
			BodyType bodyType = BodyType::Dynamic;
			float mass = 1.0f;

			// Without gravity (top-down game) a body slides on forever. Damping slows it down: 0 none, 5 stops quickly.
			float linearDamping = 0.0f;
			float angularDamping = 0.0f;
			float gravityScale = 1.0f;   // 0 ignores gravity for this body (see Physics::SetGravity)
			bool freezeRotation = false; // a character that must not spin when it bumps into something

			// Fast objects, such as a bullet, are checked more carefully so they cannot pass through another moving
			// body. Thin static walls are always safe.
			bool isBullet = false;

			void OnStart() override;
			void OnDestroy() override;

			void SetVelocity(Point velocity);
			Point GetVelocity() const;

			// A sudden push in pixels * kg per second. A mass of 1 kg hit with (100, 0) goes 100 pixels per second.
			void AddImpulse(Point impulse);

			void SetMass(float newMass);
			void SetBodyType(BodyType newType);

			bool HasBody() const;

		private:
			friend class Collider; // a Collider that starts later creates the body when it was still missing

			void CreateBody();

			std::uint32_t m_body = 0; // handle from the physics facade. 0 = no body
			Point m_velocity;
	};

} // namespace engine
