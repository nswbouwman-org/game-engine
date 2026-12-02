#include "engine/ai/NavigationAgent.h"

namespace engine
{

	void NavigationAgent::SetDestination(Point destination)
	{
		m_destination = destination;
		// TODO(US13): request a path from INavigationFacade.
	}

	void NavigationAgent::OnUpdate(float /*deltaTime*/)
	{
		// TODO(US13): move along the path (via Rigidbody so the NPC does not pass through walls).
	}

} // namespace engine