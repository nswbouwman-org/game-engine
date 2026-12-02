#pragma once

#include <cstddef>
#include <deque>
#include <vector>

namespace engine
{

	// Debug overlay top-right on screen, toggled by hotkey (US04). Internal: Engine owns it.
	//
	// Shows the FPS, the frame time in milliseconds and the number of active GameObjects.
	// These values are refreshed every 0.5 seconds so they stay readable.
	// Below the text is a graph of the frame time of the last 2 seconds, so a stutter is visible.
	class FpsCounter
	{
		public:
			// Seconds between two refreshes of the numbers.
			static constexpr float RefreshIntervalSeconds = 0.5f;

			// The graph shows this many seconds of frame times.
			static constexpr float GraphWindowSeconds = 2.0f;

			// Size of the graph in pixels. One column is GraphColumnWidth pixels wide.
			static constexpr std::size_t GraphColumnCount = 120;
			static constexpr float GraphColumnWidth = 2.0f;
			static constexpr float GraphHeight = 60.0f;

			void Toggle();
			bool IsVisible() const;

			// Call once per frame, also while the overlay is hidden, so the graph is full as soon as it is shown.
			// unscaledDeltaTime must be unscaled time, or the FPS is wrong with the US06 time scale.
			void Update(float unscaledDeltaTime, std::size_t activeObjectCount);
			void Render() const;

			// The values that are on screen now (they only change every RefreshIntervalSeconds).
			float GetShownFps() const;
			float GetShownFrameTimeMs() const;
			std::size_t GetShownObjectCount() const;

			// Frame times (seconds) of roughly the last GraphWindowSeconds, oldest first.
			const std::deque<float>& GetFrameTimes() const;

			// The graph as columns, oldest on the left. Each value is the longest frame time in
			// milliseconds that falls in that column. 0 means: no data (yet).
			std::vector<float> GetGraphColumns(std::size_t columnCount) const;

		private:
			bool m_isVisible = false;

			// Numbers on screen.
			float m_timeSinceRefresh = 0.0f;
			int m_framesSinceRefresh = 0;
			bool m_hasRefreshed = false;
			float m_shownFps = 0.0f;
			float m_shownFrameTimeMs = 0.0f;
			std::size_t m_shownObjectCount = 0;

			// Graph data.
			std::deque<float> m_frameTimes;
			double m_frameTimesTotal = 0.0; // sum of m_frameTimes, in seconds
	};

}
