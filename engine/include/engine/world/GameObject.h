// Copyright (c) 2026 Team F
#pragma once

#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "engine/core/Point.h"
#include "engine/world/Component.h"
#include "engine/world/Transform.h"

namespace engine
{

class Scene;

/**
 * A named object in a level. It always owns one Transform and may own components and children.
 */
class GameObject
{
public:
	GameObject();
	virtual ~GameObject();

	std::string name;
	std::string tag;
	bool active = true;

	Transform& GetTransform();
	const Transform& GetTransform() const;

	template <typename T, typename... argument_type>
	T* AddComponent(argument_type&&... arguments);

	template <typename T>
	T* GetComponent() const;

	Component* AdoptComponent(std::unique_ptr<Component> component);

	bool IsActiveInWorld() const;
	Point GetWorldPosition() const;
	float GetWorldRotation() const;
	Point GetWorldScale() const;

	void AddChild(std::unique_ptr<GameObject> child);
	GameObject* GetParent() const;
	Scene* GetScene() const;

	void Update(float dt);

	template <typename visitor_type>
	void Visit(visitor_type&& visitor);

	template <typename visitor_type>
	void Visit(visitor_type&& visitor) const;

private:
	friend class Scene;

	void SetScene(Scene* scene);

	Transform transform_{};
	std::vector<std::unique_ptr<Component>> components_;
	std::vector<std::unique_ptr<GameObject>> children_;
	GameObject* parent_ = nullptr;
	Scene* scene_ = nullptr;
};

template <typename T, typename... argument_type>
T* GameObject::AddComponent(argument_type&&... arguments)
{
	static_assert(std::is_base_of_v<Component, T>, "AddComponent expects a Component");
	auto component = std::make_unique<T>(std::forward<argument_type>(arguments)...);
	T* raw = component.get();
	raw->owner_ = this;
	components_.push_back(std::move(component));
	return raw;
}

template <typename T>
T* GameObject::GetComponent() const
{
	for (const std::unique_ptr<Component>& component : components_)
	{
		if (T* typed = dynamic_cast<T*>(component.get()))
			return typed;
	}
	return nullptr;
}

template <typename visitor_type>
void GameObject::Visit(visitor_type&& visitor)
{
	visitor(*this);
	for (std::unique_ptr<GameObject>& child : children_)
		child->Visit(visitor);
}

template <typename visitor_type>
void GameObject::Visit(visitor_type&& visitor) const
{
	visitor(*this);
	for (const std::unique_ptr<GameObject>& child : children_)
		child->Visit(visitor);
}

}
