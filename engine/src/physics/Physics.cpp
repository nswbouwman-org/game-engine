#include "engine/physics/Physics.h"

#include "facades/IPhysicsFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	void Physics::SetGravity(Point gravity)
	{
		if (IPhysicsFacade* physics = ServiceLocator::Get<IPhysicsFacade>())
			physics->SetGravity(gravity);
	}

	bool Physics::Raycast(Point origin, Point direction, float maxDistance, RaycastHit& hit, std::uint32_t layerMask,
		const GameObject* ignore)
	{
		const IPhysicsFacade* physics = ServiceLocator::Get<IPhysicsFacade>();
		if (physics == nullptr)
			return false;

		RaycastResult result;
		if (!physics->Raycast(origin, direction, maxDistance, layerMask, ignore, result))
			return false;

		hit.object = result.object;
		hit.point = result.point;
		hit.normal = result.normal;
		hit.distance = result.distance;
		return true;
	}

} // namespace engine
