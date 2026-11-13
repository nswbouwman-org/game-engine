// Copyright (c) 2026 Team F
#include "engine/world/GameObject.h"

#include <cstddef>

#include "engine/core/Math.h"

namespace engine
{

GameObject::GameObject() = default;

GameObject::~GameObject()
{
	for (std::unique_ptr<Component>& component : components_)
		component->OnDestroy();
}

Transform& GameObject::GetTransform()
{
	return transform_;
}

const Transform& GameObject::GetTransform() const
{
	return transform_;
}

bool GameObject::IsActiveInWorld() const
{
	if (!active)
		return false;
	if (parent_ != nullptr)
		return parent_->IsActiveInWorld();
	return true;
}

Point GameObject::GetWorldPosition() const
{
	if (parent_ == nullptr)
		return transform_.position;

	const Point parent_scale = parent_->GetWorldScale();
	Point local{ transform_.position.x * parent_scale.x, transform_.position.y * parent_scale.y };
	local = RotateClockwise(local, parent_->GetWorldRotation());
	const Point parent_position = parent_->GetWorldPosition();
	local.x += parent_position.x;
	local.y += parent_position.y;
	return local;
}

float GameObject::GetWorldRotation() const
{
	if (parent_ == nullptr)
		return transform_.rotation;
	return parent_->GetWorldRotation() + transform_.rotation;
}

Point GameObject::GetWorldScale() const
{
	if (parent_ == nullptr)
		return transform_.scale;
	const Point parent_scale = parent_->GetWorldScale();
	return Point{ parent_scale.x * transform_.scale.x, parent_scale.y * transform_.scale.y };
}

Component* GameObject::AdoptComponent(std::unique_ptr<Component> component)
{
	if (component == nullptr)
		return nullptr;
	Component* raw = component.get();
	raw->owner_ = this;
	components_.push_back(std::move(component));
	return raw;
}

void GameObject::AddChild(std::unique_ptr<GameObject> child)
{
	if (child == nullptr)
		return;
	child->parent_ = this;
	child->SetScene(scene_);
	children_.push_back(std::move(child));
}

GameObject* GameObject::GetParent() const
{
	return parent_;
}

Scene* GameObject::GetScene() const
{
	return scene_;
}

void GameObject::Update(float dt)
{
	if (!IsActiveInWorld())
		return;

	const std::size_t component_count = components_.size();
	for (std::size_t index = 0; index < component_count; ++index)
	{
		Component& component = *components_[index];
		if (!component.IsActive())
			continue;
		if (!component.is_started_)
		{
			component.OnStart();
			component.is_started_ = true;
		}
		component.OnUpdate(dt);
	}

	const std::size_t child_count = children_.size();
	for (std::size_t index = 0; index < child_count; ++index)
		children_[index]->Update(dt);
}

void GameObject::SetScene(Scene* scene)
{
	scene_ = scene;
	for (std::unique_ptr<GameObject>& child : children_)
		child->SetScene(scene);
}

}
