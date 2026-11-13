#pragma once

namespace engine
{

	// Aftellen in gamecode, bijvoorbeeld een cooldown.
	// Roep Update(deltaTime) aan in OnUpdate van je script.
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
