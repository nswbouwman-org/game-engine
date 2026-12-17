#include "engine/core/DebugDraw.h"

#include <vector>

#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		const char* const DebugFontPath = "assets/fonts/arial.ttf";

		struct DebugLine
		{
				Point from;
				Point to;
				Color color;
		};

		struct DebugRect
		{
				Point position;
				Point size;
				Color color;
		};

		struct DebugText
		{
				Point position;
				std::string text;
				Color color;
		};

		// What was drawn this frame. Engine draws it all at the end of the frame and then empties the lists.
		bool g_isEnabled = false;
		std::vector<DebugLine> g_lines;
		std::vector<DebugRect> g_rects;
		std::vector<DebugText> g_texts;

	} // namespace

	void DebugDraw::DrawLine(Point from, Point to, Color color)
	{
		if (g_isEnabled)
			g_lines.push_back({ from, to, color });
	}

	void DebugDraw::DrawRect(Point position, float width, float height, Color color)
	{
		if (g_isEnabled)
			g_rects.push_back({ position, { width, height }, color });
	}

	void DebugDraw::DrawLabel(Point position, const std::string& text, Color color)
	{
		if (g_isEnabled)
			g_texts.push_back({ position, text, color });
	}

	void DebugDraw::SetEnabled(bool isEnabled)
	{
		g_isEnabled = isEnabled;
		Clear();
	}

	bool DebugDraw::IsEnabled()
	{
		return g_isEnabled;
	}

	void DebugDraw::Render()
	{
		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		for (const DebugRect& rect : g_rects)
			renderer->DrawRect(rect.position, rect.size, rect.color);
		for (const DebugLine& line : g_lines)
			renderer->DrawLine(line.from, line.to, line.color);
		for (const DebugText& text : g_texts)
			renderer->DrawText(text.text, DebugFontPath, 14, text.position, text.color);
	}

	void DebugDraw::Clear()
	{
		g_lines.clear();
		g_rects.clear();
		g_texts.clear();
	}

} // namespace engine
