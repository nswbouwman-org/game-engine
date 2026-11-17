#include "engine/core/Clock.h"

#include <algorithm>

namespace engine
{

	void Clock::Tick()
	{
		const auto now = std::chrono::steady_clock::now();
		if (!m_hasTicked)
		{
			m_hasTicked = true;
			m_lastTick = now;
			return;
		}

		const std::chrono::duration<float> frame = now - m_lastTick;
		m_lastTick = now;

		// Begrensd, zodat een breakpoint of trage frame de wereld niet laat "teleporteren".
		m_unscaledDeltaTime = std::min(frame.count(), 0.25f);
		m_time += m_unscaledDeltaTime;
	}

	float Clock::GetTime() const
	{
		return m_time;
	}

	float Clock::GetDeltaTime() const
	{
		return m_unscaledDeltaTime * m_timeScale;
	}

	float Clock::GetUnscaledDeltaTime() const
	{
		return m_unscaledDeltaTime;
	}

	float Clock::GetFixedDeltaTime() const
	{
		return 1.0f / 60.0f;
	}

	float Clock::GetTimeScale() const
	{
		return m_timeScale;
	}

	void Clock::SetTimeScale(float scale)
	{
		// TODO(US06 Medium): grenzen (0,25x tot 4x) instelbaar maken.
		m_timeScale = std::max(scale, 0.0f);
	}

} // namespace engine
