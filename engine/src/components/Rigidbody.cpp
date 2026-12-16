#include "engine/components/Rigidbody.h"

#include <string>

#include "engine/components/Collider.h"
#include "engine/core/Logger.h"
#include "engine/world/GameObject.h"
#include "facades/IPhysicsFacade.h"
#include "physics/BodyBuilder.h"
#include "services/ServiceLocator.h"

namespace engine
{

	void Rigidbody::OnStart()
	{
		CreateBody();
	}

	void Rigidbody::OnDestroy()
	{
		if (m_body == NoBody)
			return;

		if (IPhysicsFacade* physics = ServiceLocator::Get<IPhysicsFacade>())
			physics->DestroyBody(m_body);
		m_body = NoBody;
	}

	void Rigidbody::SetVelocity(Point velocity)
	{
		m_velocity = velocity;

		if (m_body == NoBody)
			return;
		if (IPhysicsFacade* physics = ServiceLocator::Get<IPhysicsFacade>())
			physics->SetVelocity(m_body, velocity);
	}

	Point Rigidbody::GetVelocity() const
	{
		if (m_body != NoBody)
		{
			// After a collision the real velocity is not the one that was set.
			if (const IPhysicsFacade* physics = ServiceLocator::Get<IPhysicsFacade>())
				return physics->GetVelocity(m_body);
		}
		return m_velocity;
	}

	void Rigidbody::AddImpulse(Point impulse)
	{
		if (m_body == NoBody)
			return;
		if (IPhysicsFacade* physics = ServiceLocator::Get<IPhysicsFacade>())
			physics->ApplyImpulse(m_body, impulse);
	}

	void Rigidbody::SetMass(float newMass)
	{
		if (newMass <= 0.0f)
		{
			Logger::LogWarning("Rigidbody::SetMass: the mass must be more than 0, the mass was not changed");
			return;
		}

		mass = newMass;
		if (m_body == NoBody)
			return;
		if (IPhysicsFacade* physics = ServiceLocator::Get<IPhysicsFacade>())
			physics->SetMass(m_body, newMass);
	}

	void Rigidbody::SetBodyType(BodyType newType)
	{
		bodyType = newType;
		if (m_body == NoBody)
			return;
		if (IPhysicsFacade* physics = ServiceLocator::Get<IPhysicsFacade>())
			physics->SetBodyType(m_body, newType);
	}

	bool Rigidbody::HasBody() const
	{
		return m_body != NoBody;
	}

	void Rigidbody::CreateBody()
	{
		if (m_body != NoBody)
			return;

		GameObject* owner = GetGameObject();
		IPhysicsFacade* physics = ServiceLocator::Get<IPhysicsFacade>();
		if (owner == nullptr || physics == nullptr)
			return;

		Collider* collider = owner->GetComponent<Collider>();
		if (collider == nullptr)
		{
			Logger::LogWarning(
				"Rigidbody on '" + owner->name + "' has no Collider, so it does not take part in physics");
			return;
		}

		// A Collider that started before this Rigidbody existed made a static body for itself. That one is replaced.
		collider->ReleaseStaticBody();

		BodyDescription description;
		description.owner = owner;
		description.type = bodyType;
		description.mass = mass > 0.0f ? mass : 1.0f;
		description.linearDamping = linearDamping;
		description.angularDamping = angularDamping;
		description.gravityScale = gravityScale;
		description.freezeRotation = freezeRotation;
		description.isBullet = isBullet;
		description.velocity = m_velocity;
		description.shape = DescribeShape(*collider);
		m_body = physics->CreateBody(description);
	}

} // namespace engine
