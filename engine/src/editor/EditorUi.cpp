#include "editor/EditorUi.h"

#include "facades/IRenderFacade.h"

namespace engine::editor_ui
{

	bool HitTest(const std::vector<HitRect>& rects, Point mouse, int& outId)
	{
		for (auto it = rects.rbegin(); it != rects.rend(); ++it)
		{
			if (mouse.x >= it->x && mouse.x <= it->x + it->w && mouse.y >= it->y && mouse.y <= it->y + it->h)
			{
				outId = it->id;
				return true;
			}
		}
		return false;
	}

	void DrawAxisRow(IRenderFacade& renderer, std::vector<HitRect>& hits, float rx, float rowY,
		const std::string& label, int minusId, int plusId)
	{
		renderer.DrawText(label, FontPath, 14, { rx, rowY }, PanelFg);
		renderer.DrawText("-", FontPath, 18, { rx + 110.0f, rowY - 4.0f }, Accent);
		renderer.DrawText("+", FontPath, 18, { rx + 140.0f, rowY - 4.0f }, Accent);
		hits.push_back(HitRect{ rx + 100.0f, rowY - 6.0f, 24.0f, 24.0f, minusId });
		hits.push_back(HitRect{ rx + 130.0f, rowY - 6.0f, 24.0f, 24.0f, plusId });
	}

} // namespace engine::editor_ui
