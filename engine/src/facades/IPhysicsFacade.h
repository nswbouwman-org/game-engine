#pragma once

namespace engine
{

	class IPhysicsFacade
	{
		public:
			virtual ~IPhysicsFacade() = default;

			// One fixed simulation step. Engine calls this with a fixed timestep.
			virtual void Step(float fixedDeltaTime) = 0;

			// TODO(US14): RegisterBody / UnregisterBody for Rigidbody + Collider.
			// TODO(US14 Maximum): Raycast.
	};

} // namespace engine