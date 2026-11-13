// Copyright (c) 2026 Team F
#include "CameraFollow.h"

#include "engine/world/GameObject.h"
#include "engine/world/Scene.h"

namespace game
{

void CameraFollow::SetProperty(const std::string& key, const std::string& value)
{
	if (key == "targetTag")
		target_tag_ = value;
}

void CameraFollow::OnUpdate(float)
{
	engine::GameObject* camera = GetGameObject();
	if (camera == nullptr || camera->GetScene() == nullptr || camera->GetParent() != nullptr)
		return;

	engine::GameObject* target = camera->GetScene()->FindByTag(target_tag_);
	if (target == nullptr)
		return;
	camera->GetTransform().position = target->GetWorldPosition();
}

}
