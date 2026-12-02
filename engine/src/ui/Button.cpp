#include "engine/ui/Button.h"

#include "engine/input/Input.h"
#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		Point ButtonBoxSize(const Button& button, IRenderFacade* renderer)
		{
			const float textWidth =
				renderer != nullptr ? renderer->MeasureTextWidth(button.text, button.fontPath, button.size) : 0.0f;
			const float boxWidth = button.width > 0.0f ? button.width : textWidth;
			const float boxHeight = button.height > 0.0f ? button.height : static_cast<float>(button.size);
			return { boxWidth, boxHeight };
		}

	} // namespace

	bool Button::IsPointerOver() const
	{
		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		const Point mouse = Input::GetMousePosition();
		const Point pos = GetScreenPosition();
		const Point box = ButtonBoxSize(*this, renderer);
		return mouse.x >= pos.x && mouse.x <= pos.x + box.x && mouse.y >= pos.y && mouse.y <= pos.y + box.y;
	}

	void Button::UpdateSelf(float /*deltaTime*/)
	{
		if (!interactable)
		{
			color = normalColor;
			return;
		}

		const bool hovered = IsPointerOver();
		color = hovered ? hoverColor : normalColor;

		if (hovered && Input::GetMouseButtonDown(MouseButton::Left) && onClick)
			onClick();
	}

	void Button::RenderSelf()
	{
		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		const Point pos = GetScreenPosition();
		const float textWidth = renderer->MeasureTextWidth(text, fontPath, size);
		const Point box = ButtonBoxSize(*this, renderer);
		const Point textPos{ pos.x + (box.x - textWidth) * 0.5f, pos.y + (box.y - static_cast<float>(size)) * 0.5f };

		renderer->DrawText(text, fontPath, size, textPos, color);
	}

} // namespace engine
