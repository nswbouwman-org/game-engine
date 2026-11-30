#include "engine/components/Sprite.h"

#include "engine/world/GameObject.h"
#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	void Sprite::OnRender()
	{
		if (texturePath.empty())
			return;

		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		// The sprite supplies what to draw. IRenderFacade performs the draw.
		const GameObject* object = GetGameObject();
		const Transform& transform = object->GetTransform();
		renderer->DrawSprite(
			texturePath, object->GetWorldPosition(), transform.rotation, transform.scale, tint, sourceRect);
	}

} // namespace engine