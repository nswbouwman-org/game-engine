#pragma once

#include <chrono>

namespace engine
{

	// Measures time per frame. Engine calls Tick() once per frame.
	class Clock
	{
		public:
			void Tick();

			// Time since start, in seconds (not scaled).
			float GetTime() const;

			// Previous frame time, multiplied by the time scale (0 while paused).
			// This goes to OnUpdate and to physics.
			float GetDeltaTime() const;

			// Real previous frame time. For the FPS counter and the UI (US04, US06).
			float GetUnscaledDeltaTime() const;

			// Fixed step for physics: 1/60 second.
			float GetFixedDeltaTime() const;

			// Gameplay speed (US06). 1 = normal, 2 = twice as fast.
			float GetTimeScale() const;
			void SetTimeScale(float scale); // clamped between the configured limits
			void SetTimeScaleLimits(float minScale, float maxScale);

			// Pause leaves the time scale unchanged so resuming continues at the same speed.
			bool IsPaused() const;
			void SetPaused(bool isPaused);

		private:
			std::chrono::steady_clock::time_point m_lastTick{};
			bool m_hasTicked = false;
			float m_time = 0.0f;
			float m_unscaledDeltaTime = 0.0f;
			float m_timeScale = 1.0f;
			float m_minTimeScale = 0.25f;
			float m_maxTimeScale = 4.0f;
			bool m_isPaused = false;
	};

} // namespace engine