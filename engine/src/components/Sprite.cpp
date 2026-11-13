// Copyright (c) 2026 Team F
#include "engine/components/Sprite.h"

#include "engine/world/GameObject.h"
#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

void Sprite::Render()
{
	if (texturePath.empty())
		return;

	IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
	const GameObject* object = GetGameObject();
	if (renderer == nullptr || object == nullptr)
		return;

	renderer->DrawSprite(texturePath, object->GetWorldPosition(), object->GetWorldRotation(), object->GetWorldScale(), tint);
}

}
