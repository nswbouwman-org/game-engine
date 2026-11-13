#include "engine/ai/NavigationAgent.h"

namespace engine
{

	void NavigationAgent::SetDestination(Point destination)
	{
		m_destination = destination;
		// TODO(US13): route opvragen bij het NavigationSystem.
	}

	void NavigationAgent::OnUpdate(float /*deltaTime*/)
	{
		// TODO(US13): langs de route bewegen (via de Rigidbody, zodat de NPC niet door muren gaat).
	}

} // namespace engine
