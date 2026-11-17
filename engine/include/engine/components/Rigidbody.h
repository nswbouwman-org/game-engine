#pragma once

#include "engine/components/Component.h"
#include "engine/core/Point.h"

namespace engine
{

	enum class BodyType
	{
		Static,    // muren: bewegen nooit
		Dynamic,   // bewegen en botsen
		Kinematic, // bewegen vanuit code, worden niet geduwd
	};

	// Laat een GameObject meedoen met physics (US14). Werkt samen met een Collider.
	class Rigidbody : public Component
	{
		public:
			BodyType bodyType = BodyType::Dynamic;
			float mass = 1.0f;

			// TODO(US14): aanmelden bij IPhysicsFacade in OnStart, afmelden in OnDestroy.
			void SetVelocity(Point velocity);
			Point GetVelocity() const;

		private:
			Point m_velocity;
	};

} // namespace engine
