#include "facades/PhysicsFacade.h"

#include "services/EventQueue.h"

namespace engine
{

	PhysicsFacade::PhysicsFacade(EventQueue& eventQueue)
		: m_eventQueue(eventQueue)
	{
		b2WorldDef worldDef = b2DefaultWorldDef();
		worldDef.gravity = b2Vec2{ 0.0f, 0.0f }; // top-down: no gravity
		m_world = b2CreateWorld(&worldDef);
	}

	PhysicsFacade::~PhysicsFacade()
	{
		b2DestroyWorld(m_world);
	}

	void PhysicsFacade::Step(float fixedDeltaTime)
	{
		b2World_Step(m_world, fixedDeltaTime, 4); // 4 substeps, as Box2D recommends

		// TODO(US14): fetch contact events with b2World_GetContactEvents and push
		//             CollisionEvent onto m_eventQueue (see technical document 6.5).
		// TODO(US14): write dynamic body positions back to Transform.
		(void)m_eventQueue;
	}

} // namespace engine