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

		// The component does not know SFML: it only passes the path and Transform.
		const GameObject* object = GetGameObject();
		const Transform& transform = object->GetTransform();
		renderer->DrawSprite(
			texturePath, object->GetWorldPosition(), transform.rotation, transform.scale, tint, sourceRect);
	}

} // namespace engine