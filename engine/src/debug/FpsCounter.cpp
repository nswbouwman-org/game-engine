#include "debug/FpsCounter.h"

#include <algorithm>
#include <cmath>
#include <format>
#include <string>

#include "engine/core/Color.h"
#include "engine/core/Point.h"
#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		constexpr const char* DebugFontPath = "assets/fonts/arial.ttf";
		constexpr unsigned FontSize = 16;

		constexpr float PanelMargin = 10.0f; // distance to the top and right edge of the window
		constexpr float PanelPadding = 8.0f;
		constexpr float LineHeight = 18.0f;
		constexpr float TextLineCount = 3.0f;
		constexpr float GapBeforeGraph = 4.0f;

		// The graph never zooms in further than this, so a steady 60 FPS stays a low bar.
		constexpr float GraphMinScaleMs = 33.4f; // 30 FPS, the minimum for this engine

		// Colors of the graph bars: smooth, noticeable, bad.
		constexpr float SmoothFrameMs = 20.0f;
		constexpr float AcceptableFrameMs = 33.4f;

		const Color TextColor{ 1.0f, 1.0f, 1.0f, 1.0f };
		const Color PanelColor{ 0.0f, 0.0f, 0.0f, 0.6f };
		const Color SmoothColor{ 0.35f, 0.85f, 0.35f, 1.0f };
		const Color AcceptableColor{ 0.95f, 0.85f, 0.25f, 1.0f };
		const Color SlowColor{ 0.95f, 0.30f, 0.25f, 1.0f };

		Color ColorForFrameTime(float frameTimeMs)
		{
			if (frameTimeMs <= SmoothFrameMs)
				return SmoothColor;
			if (frameTimeMs <= AcceptableFrameMs)
				return AcceptableColor;
			return SlowColor;
		}

	} // namespace

	void FpsCounter::Toggle()
	{
		m_isVisible = !m_isVisible;
	}

	bool FpsCounter::IsVisible() const
	{
		return m_isVisible;
	}

	void FpsCounter::Update(float unscaledDeltaTime, std::size_t activeObjectCount)
	{
		// Graph: remember this frame, and forget frames that are older than the window.
		if (unscaledDeltaTime > 0.0f)
		{
			m_frameTimes.push_back(unscaledDeltaTime);
			m_frameTimesTotal += unscaledDeltaTime;

			// Keep a frame only while the newer frames do not already fill the whole window.
			while (m_frameTimes.size() > 1 && m_frameTimesTotal - m_frameTimes.front() >= GraphWindowSeconds)
			{
				m_frameTimesTotal -= m_frameTimes.front();
				m_frameTimes.pop_front();
			}
		}

		// Numbers: refresh the displayed values every 0.5 seconds.
		m_timeSinceRefresh += unscaledDeltaTime;
		++m_framesSinceRefresh;
		if (m_timeSinceRefresh >= RefreshIntervalSeconds)
		{
			m_shownFps = static_cast<float>(m_framesSinceRefresh) / m_timeSinceRefresh;
			m_shownFrameTimeMs = m_timeSinceRefresh / static_cast<float>(m_framesSinceRefresh) * 1000.0f;
			m_shownObjectCount = activeObjectCount;
			m_hasRefreshed = true;

			m_timeSinceRefresh = 0.0f;
			m_framesSinceRefresh = 0;
		}
	}

	void FpsCounter::Render() const
	{
		if (!m_isVisible)
			return;

		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		// The panel sits in the top-right corner and stays there when the window size changes.
		const float graphWidth = static_cast<float>(GraphColumnCount) * GraphColumnWidth;
		const Point panelSize{ graphWidth + 2.0f * PanelPadding,
			2.0f * PanelPadding + TextLineCount * LineHeight + GapBeforeGraph + GraphHeight };
		const Point panelPosition{ renderer->GetWindowSize().x - panelSize.x - PanelMargin, PanelMargin };

		renderer->SetScreenView();
		renderer->DrawRect(panelPosition, panelSize, PanelColor);

		// Text. Before the first refresh there is nothing to show yet.
		const std::string fpsText = m_hasRefreshed ? std::format("FPS: {:.0f}", m_shownFps) : "FPS: --";
		const std::string frameTimeText =
			m_hasRefreshed ? std::format("Frame: {:.1f} ms", m_shownFrameTimeMs) : "Frame: -- ms";
		const std::string objectsText = std::format("Objects: {}", m_shownObjectCount);

		const Point textPosition = panelPosition + Point{ PanelPadding, PanelPadding };
		renderer->DrawText(fpsText, DebugFontPath, FontSize, textPosition, TextColor);
		renderer->DrawText(frameTimeText, DebugFontPath, FontSize, textPosition + Point{ 0.0f, LineHeight }, TextColor);
		renderer->DrawText(
			objectsText, DebugFontPath, FontSize, textPosition + Point{ 0.0f, 2.0f * LineHeight }, TextColor);

		// Graph: one bar per column, the taller the bar the longer the frame took.
		const std::vector<float> columns = GetGraphColumns(GraphColumnCount);
		const float peakMs = *std::max_element(columns.begin(), columns.end());
		const float scaleMs = std::max(peakMs, GraphMinScaleMs);

		const Point graphPosition = textPosition + Point{ 0.0f, TextLineCount * LineHeight + GapBeforeGraph };
		for (std::size_t i = 0; i < columns.size(); ++i)
		{
			if (columns[i] <= 0.0f)
				continue;

			const float barHeight = std::min(columns[i] / scaleMs, 1.0f) * GraphHeight;
			const Point barPosition{ graphPosition.x + static_cast<float>(i) * GraphColumnWidth,
				graphPosition.y + GraphHeight - barHeight };
			renderer->DrawRect(barPosition, { GraphColumnWidth, barHeight }, ColorForFrameTime(columns[i]));
		}
	}

	float FpsCounter::GetShownFps() const
	{
		return m_shownFps;
	}

	float FpsCounter::GetShownFrameTimeMs() const
	{
		return m_shownFrameTimeMs;
	}

	std::size_t FpsCounter::GetShownObjectCount() const
	{
		return m_shownObjectCount;
	}

	const std::deque<float>& FpsCounter::GetFrameTimes() const
	{
		return m_frameTimes;
	}

	std::vector<float> FpsCounter::GetGraphColumns(std::size_t columnCount) const
	{
		std::vector<float> columns(columnCount, 0.0f);
		if (columnCount == 0)
			return columns;

		// Walk from the newest frame to the oldest. A frame that took long covers several columns.
		// Column 0 of the walk is the newest, the result is reversed at the end: oldest on the left.
		const double columnSeconds = static_cast<double>(GraphWindowSeconds) / static_cast<double>(columnCount);
		double age = 0.0; // seconds between now and the end of the frame we look at

		for (auto frame = m_frameTimes.rbegin(); frame != m_frameTimes.rend(); ++frame)
		{
			const double frameEnd = age + static_cast<double>(*frame);
			const auto firstColumn = static_cast<std::size_t>(std::floor(age / columnSeconds));
			if (firstColumn >= columnCount)
				break; // older than the window

			// ceil - 1: a frame that ends exactly on a column border does not touch the next column.
			const double lastIndex = std::ceil(frameEnd / columnSeconds) - 1.0;
			const std::size_t lastColumn =
				std::min(columnCount - 1, std::max(firstColumn, static_cast<std::size_t>(std::max(lastIndex, 0.0))));

			const float frameMs = *frame * 1000.0f;
			for (std::size_t column = firstColumn; column <= lastColumn; ++column)
				columns[column] = std::max(columns[column], frameMs);

			age = frameEnd;
		}

		std::reverse(columns.begin(), columns.end());
		return columns;
	}

} // namespace engine
