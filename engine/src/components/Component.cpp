// Copyright (c) 2026 Team F
#include "engine/world/Component.h"

#include "engine/world/GameObject.h"

namespace engine
{

void Component::OnStart()
{
}

void Component::OnUpdate(float)
{
}

void Component::OnDestroy()
{
}

GameObject* Component::GetGameObject() const
{
	return owner_;
}

Transform& Component::GetTransform()
{
	return owner_->GetTransform();
}

const Transform& Component::GetTransform() const
{
	return owner_->GetTransform();
}

bool Component::IsActive() const
{
	return active_;
}

void Component::SetActive(bool active)
{
	active_ = active;
}

}
