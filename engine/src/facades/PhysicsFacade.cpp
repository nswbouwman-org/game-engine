#include "facades/PhysicsFacade.h"

#include "services/EventQueue.h"

namespace engine
{

	PhysicsFacade::PhysicsFacade(EventQueue& eventQueue)
		: m_eventQueue(eventQueue)
	{
		b2WorldDef worldDef = b2DefaultWorldDef();
		worldDef.gravity = b2Vec2{ 0.0f, 0.0f }; // top-down: geen zwaartekracht
		m_world = b2CreateWorld(&worldDef);
	}

	PhysicsFacade::~PhysicsFacade()
	{
		b2DestroyWorld(m_world);
	}

	void PhysicsFacade::Step(float fixedDeltaTime)
	{
		b2World_Step(m_world, fixedDeltaTime, 4); // 4 substeps, zoals Box2D aanraadt

		// TODO(US14): contactevents ophalen met b2World_GetContactEvents en als
		//             CollisionEvent op m_eventQueue zetten (zie technisch document 6.5).
		// TODO(US14): posities van dynamische bodies terugschrijven naar de Transform.
		(void)m_eventQueue;
	}

} // namespace engine
