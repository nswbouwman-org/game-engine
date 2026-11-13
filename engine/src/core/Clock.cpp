// Copyright (c) 2026 Team F
#include "engine/core/Clock.h"

#include <algorithm>

namespace engine
{

void Clock::Tick()
{
	const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
	if (!is_started_)
	{
		is_started_ = true;
		last_ = now;
		delta_seconds_ = 0.f;
		return;
	}

	const std::chrono::duration<float> frame = now - last_;
	last_ = now;
	delta_seconds_ = std::min(frame.count(), 0.05f);
	elapsed_seconds_ += delta_seconds_;
}

float Clock::GetTime() const
{
	return elapsed_seconds_;
}

float Clock::GetDeltaTime() const
{
	return delta_seconds_;
}

float Clock::GetFixedDeltaTime() const
{
	return 1.f / 60.f;
}

}
