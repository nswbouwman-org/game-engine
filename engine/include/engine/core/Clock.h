// Copyright (c) 2026 Team F
#pragma once

#include <chrono>

namespace engine
{

/**
 * Frame clock. GetDeltaTime is clamped so one slow frame cannot teleport the world.
 */
class Clock
{
public:
	void Tick();

	float GetTime() const;
	float GetDeltaTime() const;
	float GetFixedDeltaTime() const;

private:
	std::chrono::steady_clock::time_point last_{};
	float elapsed_seconds_ = 0.f;
	float delta_seconds_ = 0.f;
	bool is_started_ = false;
};

}
