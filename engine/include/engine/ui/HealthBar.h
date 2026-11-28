#pragma once

#include "engine/core/Color.h"
#include "engine/ui/UIObject.h"

namespace engine
{

	class HealthBar : public UIObject
	{
		public:
			float maxHealth = 100.0f;
			float health = 100.0f;
			Color backgroundColor{ 0.15f, 0.15f, 0.15f, 0.9f };
			Color fillColor{ 0.2f, 0.8f, 0.25f, 1.0f };

		protected:
			void RenderSelf() override;
	};

} // namespace engine
