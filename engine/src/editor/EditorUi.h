#pragma once

#include <string>
#include <vector>

#include "engine/core/Color.h"
#include "engine/core/Point.h"

namespace engine
{

	class IRenderFacade;

	struct HitRect
	{
			float x = 0.0f;
			float y = 0.0f;
			float w = 0.0f;
			float h = 0.0f;
			int id = 0;
	};

	namespace editor_ui
	{
		inline constexpr const char* FontPath = "assets/fonts/arial.ttf";
		inline constexpr Color PanelBg{ 0.05f, 0.07f, 0.10f, 0.88f };
		inline constexpr Color PanelFg{ 0.95f, 0.96f, 1.0f, 1.0f };
		inline constexpr Color Accent{ 0.35f, 0.75f, 1.0f, 1.0f };
		inline constexpr float LeftPanelWidth = 210.0f;
		inline constexpr float PaletteListTop = 248.0f;
		inline constexpr float PaletteRowHeight = 28.0f;
		inline constexpr float PaletteThumbSize = 22.0f;
		inline constexpr int PaletteHitBase = 100;

		bool HitTest(const std::vector<HitRect>& rects, Point mouse, int& outId);

		void DrawAxisRow(IRenderFacade& renderer, std::vector<HitRect>& hits, float rx, float rowY,
			const std::string& label, int minusId, int plusId);
	} // namespace editor_ui

} // namespace engine
