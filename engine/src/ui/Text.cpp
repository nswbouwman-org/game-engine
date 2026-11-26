#include "engine/ui/Text.h"

#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	void Text::RenderSelf()
	{
		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		renderer->DrawText(text, fontPath, size, GetScreenPosition(), color);
	}

} // namespace engine
