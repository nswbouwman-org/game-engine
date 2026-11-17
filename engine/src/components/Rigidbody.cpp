#include "engine/components/Rigidbody.h"

namespace engine
{

	// TODO(US14): de snelheid doorgeven aan de body in PhysicsFacade.

	void Rigidbody::SetVelocity(Point velocity)
	{
		m_velocity = velocity;
	}

	Point Rigidbody::GetVelocity() const
	{
		return m_velocity;
	}

} // namespace engine
