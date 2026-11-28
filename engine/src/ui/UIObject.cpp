#include "engine/ui/UIObject.h"

#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		Point AnchorOrigin(UIAnchor anchor, Point windowSize)
		{
			switch (anchor)
			{
				case UIAnchor::TopLeft:
					return { 0.0f, 0.0f };
				case UIAnchor::TopCenter:
					return { windowSize.x * 0.5f, 0.0f };
				case UIAnchor::TopRight:
					return { windowSize.x, 0.0f };
				case UIAnchor::CenterLeft:
					return { 0.0f, windowSize.y * 0.5f };
				case UIAnchor::Center:
					return { windowSize.x * 0.5f, windowSize.y * 0.5f };
				case UIAnchor::CenterRight:
					return { windowSize.x, windowSize.y * 0.5f };
				case UIAnchor::BottomLeft:
					return { 0.0f, windowSize.y };
				case UIAnchor::BottomCenter:
					return { windowSize.x * 0.5f, windowSize.y };
				case UIAnchor::BottomRight:
					return { windowSize.x, windowSize.y };
			}
			return { 0.0f, 0.0f };
		}

	} // namespace

	Point UIObject::GetScreenPosition() const
	{
		Point windowSize{ 1280.0f, 720.0f };
		if (const IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>())
			windowSize = renderer->GetWindowSize();

		return AnchorOrigin(anchor, windowSize) + GetWorldPosition();
	}

} // namespace engine
