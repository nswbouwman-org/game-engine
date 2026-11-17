#pragma once

namespace engine
{

	class IPhysicsFacade
	{
		public:
			virtual ~IPhysicsFacade() = default;

			// Eén vaste stap van de simulatie. Engine roept dit aan met een vaste tijdstap.
			virtual void Step(float fixedDeltaTime) = 0;

			// TODO(US14): RegisterBody / UnregisterBody voor Rigidbody + Collider.
			// TODO(US14 Maximum): Raycast.
	};

} // namespace engine
