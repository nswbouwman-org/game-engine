#pragma once

#include <chrono>

namespace engine
{

	// Meet de tijd per frame. Engine roept Tick() één keer per frame aan.
	class Clock
	{
		public:
			void Tick();

			// Tijd sinds de start, in seconden (niet geschaald).
			float GetTime() const;

			// Tijd van de vorige frame, vermenigvuldigd met de time scale (0 tijdens pauze).
			// Dit gaat naar OnUpdate en naar physics.
			float GetDeltaTime() const;

			// Echte tijd van de vorige frame. Voor de FPS-teller en de UI (US04, US06).
			float GetUnscaledDeltaTime() const;

			// Vaste stap voor physics: 1/60 seconde.
			float GetFixedDeltaTime() const;

			// Gameplay-snelheid (US06). 1 = normaal, 2 = twee keer zo snel.
			float GetTimeScale() const;
			void SetTimeScale(float scale); // begrensd tussen de ingestelde grenzen
			void SetTimeScaleLimits(float minScale, float maxScale);

			// Pauze laat de time scale ongemoeid, zodat hervatten op dezelfde snelheid doorgaat.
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
