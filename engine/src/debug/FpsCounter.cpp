#include "debug/FpsCounter.h"

namespace engine
{

	void FpsCounter::Toggle()
	{
		m_isVisible = !m_isVisible;
	}

	void FpsCounter::Update(float unscaledDeltaTime)
	{
		// Elke 0,5 seconde de getoonde waarde bijwerken.
		m_timeSinceRefresh += unscaledDeltaTime;
		++m_framesSinceRefresh;
		if (m_timeSinceRefresh >= 0.5f)
		{
			m_shownFps = static_cast<float>(m_framesSinceRefresh) / m_timeSinceRefresh;
			m_timeSinceRefresh = 0.0f;
			m_framesSinceRefresh = 0;
		}
	}

	void FpsCounter::Render()
	{
		if (!m_isVisible)
			return;
		// TODO(US04): m_shownFps rechtsboven tekenen (heeft DrawText van US08 nodig).
	}

} // namespace engine
