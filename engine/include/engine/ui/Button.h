#pragma once

#include <functional>

#include "engine/core/Color.h"
#include "engine/ui/Text.h"

namespace engine
{

	class Button : public Text
	{
		public:
			bool interactable = true;
			std::function<void()> onClick;
			Color normalColor{ 1.0f, 1.0f, 1.0f, 1.0f };
			Color hoverColor{ 1.0f, 0.85f, 0.4f, 1.0f };

		protected:
			void UpdateSelf(float deltaTime) override;
			void RenderSelf() override;

		private:
			bool IsPointerOver() const;
	};

} // namespace engine
