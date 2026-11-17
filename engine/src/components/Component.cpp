#include "engine/components/Component.h"

#include "engine/world/GameObject.h"

namespace engine
{

	GameObject* Component::GetGameObject() const
	{
		return m_gameObject;
	}

	Transform& Component::GetTransform() const
	{
		return m_gameObject->GetTransform();
	}

	Scene* Component::GetScene() const
	{
		return m_gameObject != nullptr ? m_gameObject->GetScene() : nullptr;
	}

	bool Component::IsActive() const
	{
		return m_isActive;
	}

	void Component::SetActive(bool isActive)
	{
		m_isActive = isActive;
	}

} // namespace engine
