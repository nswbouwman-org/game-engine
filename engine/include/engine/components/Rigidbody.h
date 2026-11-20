#pragma once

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

	// Lets a GameObject participate in physics (US14). Works together with a Collider.
	class Rigidbody : public Component
	{
		public:
			BodyType bodyType = BodyType::Dynamic;
			float mass = 1.0f;

			// TODO(US14): register with IPhysicsFacade in OnStart, unregister in OnDestroy.
			void SetVelocity(Point velocity);
			Point GetVelocity() const;

		private:
			Point m_velocity;
	};

} // namespace engine