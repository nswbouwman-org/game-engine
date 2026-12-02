#include "engine/core/Timer.h"

namespace engine
{

	Timer::Timer(float durationSeconds)
		: duration(durationSeconds)
	{
	}

	void Timer::Update(float deltaTime)
	{
		elapsed += deltaTime;
	}

	bool Timer::IsFinished() const
	{
		return elapsed >= duration;
	}

	void Timer::Reset()
	{
		elapsed = 0.0f;
	}

} // namespace engine
