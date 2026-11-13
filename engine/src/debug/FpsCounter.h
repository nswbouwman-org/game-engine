#pragma once

namespace engine
{

	// FPS-teller rechtsboven in beeld, aan en uit met een sneltoets (US04). Intern: Engine is eigenaar.
	class FpsCounter
	{
		public:
			void Toggle();
			void Update(float unscaledDeltaTime); // ongeschaalde tijd, anders klopt de FPS niet bij US06
			void Render();

		private:
			bool m_isVisible = false;
			float m_timeSinceRefresh = 0.0f;
			int m_framesSinceRefresh = 0;
			float m_shownFps = 0.0f;
	};

} // namespace engine
