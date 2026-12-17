#include "engine/ui/Image.h"

#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	void Image::RenderSelf()
	{
		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr || texturePath.empty())
			return;

		Point source = textureSize;
		if (!sourceRect.IsEmpty())
			source = { static_cast<float>(sourceRect.width), static_cast<float>(sourceRect.height) };
		if (source.x <= 0.0f)
			source.x = 1.0f;
		if (source.y <= 0.0f)
			source.y = 1.0f;

		if (coverWindow)
		{
			const Point window = renderer->GetWindowSize();
			const Point scale{ window.x / source.x, window.y / source.y };
			renderer->DrawSprite(texturePath, { window.x * 0.5f, window.y * 0.5f }, 0.0f, scale, tint, sourceRect);
			return;
		}

		const float drawnWidth = width > 0.0f ? width : source.x;
		const float drawnHeight = height > 0.0f ? height : source.y;
		const Point topLeft = GetScreenPosition();
		const Point center{ topLeft.x + drawnWidth * 0.5f, topLeft.y + drawnHeight * 0.5f };
		const Point scale{ drawnWidth / source.x, drawnHeight / source.y };
		renderer->DrawSprite(texturePath, center, 0.0f, scale, tint, sourceRect);
	}

} // namespace engine
