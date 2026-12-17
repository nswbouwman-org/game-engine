#pragma once

#include <functional>
#include <string>

#include "engine/core/Color.h"
#include "engine/core/IntRect.h"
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

			// Label color when texturePath is set. Text-only buttons use normalColor and hoverColor instead.
			Color textColor{ 0.08f, 0.16f, 0.1f, 1.0f };

			// Optional image, drawn behind the text and scaled to width and height.
			// sourceRect is the region in texture pixels. It is required for scaling; an empty rect draws the
			// texture at its native size.
			std::string texturePath;
			IntRect sourceRect{};

			// Drawn instead of texturePath while the pointer is over the button. Empty keeps texturePath.
			std::string hoverTexture;

		protected:
			void UpdateSelf(float deltaTime) override;
			void RenderSelf() override;

		private:
			bool IsPointerOver() const;
	};

} // namespace engine
