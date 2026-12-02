#pragma once

namespace engine
{

	// Countdown in game code, for example a cooldown.
	// Call Update(deltaTime) in OnUpdate of your script.
	class Timer
	{
		public:
			explicit Timer(float durationSeconds = 0.0f);

			void Update(float deltaTime);
			bool IsFinished() const;
			void Reset();

			float duration = 0.0f;
			float elapsed = 0.0f;
	};

} // namespace engine