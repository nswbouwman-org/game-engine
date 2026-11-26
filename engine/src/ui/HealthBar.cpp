#include "engine/ui/HealthBar.h"

#include <algorithm>

#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	void HealthBar::RenderSelf()
	{
		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		const Point pos = GetScreenPosition();
		const float barWidth = width > 0.0f ? width : 200.0f;
		const float barHeight = height > 0.0f ? height : 20.0f;
		const float ratio = maxHealth > 0.0f ? std::clamp(health / maxHealth, 0.0f, 1.0f) : 0.0f;

		renderer->DrawRect(pos, { barWidth, barHeight }, backgroundColor);
		if (ratio > 0.0f)
			renderer->DrawRect(pos, { barWidth * ratio, barHeight }, fillColor);
	}

} // namespace engine
