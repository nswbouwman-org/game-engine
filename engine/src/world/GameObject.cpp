#include "engine/world/GameObject.h"

#include <algorithm>
#include <cstddef>

namespace engine
{

	Transform& GameObject::GetTransform()
	{
		return m_transform;
	}

	const Transform& GameObject::GetTransform() const
	{
		return m_transform;
	}

	Point GameObject::GetWorldPosition() const
	{
		if (m_parent == nullptr)
			return m_transform.position;

		// TODO(US05 Maximum): ook de rotatie en schaal van de parent meenemen.
		return m_parent->GetWorldPosition() + m_transform.position;
	}

	void GameObject::SetParent(GameObject* newParent)
	{
		if (newParent == m_parent || newParent == this)
			return;

		if (m_parent != nullptr)
			std::erase(m_parent->m_children, this);

		m_parent = newParent;

		if (m_parent != nullptr)
			m_parent->m_children.push_back(this);
	}

	GameObject* GameObject::GetParent() const
	{
		return m_parent;
	}

	const std::vector<GameObject*>& GameObject::GetChildren() const
	{
		return m_children;
	}

	bool GameObject::IsActiveInWorld() const
	{
		if (!active)
			return false;
		return m_parent == nullptr || m_parent->IsActiveInWorld();
	}

	Scene* GameObject::GetScene() const
	{
		return m_scene;
	}

	void GameObject::Update(float deltaTime)
	{
		if (!IsActiveInWorld())
			return;

		// Met een index en een vaste count: een component dat tijdens OnUpdate wordt
		// toegevoegd, doet pas de volgende frame mee en de lus loopt niet stuk.
		const std::size_t count = m_components.size();
		for (std::size_t i = 0; i < count; ++i)
		{
			Component& component = *m_components[i];
			if (!component.IsActive() || component.m_isMarkedForRemoval)
				continue;

			if (!component.m_hasStarted)
			{
				component.m_hasStarted = true;
				component.OnStart();
			}
			component.OnUpdate(deltaTime);
		}
	}

	void GameObject::Render()
	{
		if (!IsActiveInWorld())
			return;

		for (const auto& component : m_components)
		{
			if (component->IsActive() && !component->m_isMarkedForRemoval)
				component->OnRender();
		}
		RenderSelf();
	}

	void GameObject::RemoveMarkedComponents()
	{
		for (const auto& component : m_components)
		{
			if (component->m_isMarkedForRemoval)
				component->OnDestroy();
		}
		std::erase_if(
			m_components, [](const std::unique_ptr<Component>& component) { return component->m_isMarkedForRemoval; });
	}

	void GameObject::DestroyAllComponents()
	{
		for (const auto& component : m_components)
			component->OnDestroy();
		m_components.clear();
	}

} // namespace engine
