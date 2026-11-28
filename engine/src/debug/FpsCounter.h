#pragma once

namespace engine
{

	// FPS counter top-right on screen, toggled by hotkey (US04). Internal: Engine owns it.
	class FpsCounter
	{
		public:
			void Toggle();
			void Update(float unscaledDeltaTime); // unscaled time, or FPS is wrong with US06 time scale
			void Render();

		private:
			bool m_isVisible = false;
			float m_timeSinceRefresh = 0.0f;
			int m_framesSinceRefresh = 0;
			float m_shownFps = 0.0f;
	};

} // namespace engine