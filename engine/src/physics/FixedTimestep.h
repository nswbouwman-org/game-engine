#pragma once

#include <algorithm>

namespace engine
{

	// Turns frames of varying length into whole physics steps of a fixed length (US14 Medium).
	// Box2D is most stable with a fixed timestep.
	//
	// deltaTime is the time scaled by the gameplay speed (Clock::GetDeltaTime), so physics follows the time scale
	// of US06: at 2x twice as many steps run per second, when paused none run.
	//
	// Returns how many steps to run. The leftover time stays in the accumulator for the next frame.
	// A very long frame never asks for more than maxCatchUp seconds of steps, so the game cannot freeze in a spiral.
	inline int ConsumeFixedSteps(float& accumulator, float deltaTime, float fixedDeltaTime, float maxCatchUp = 0.25f)
	{
		if (fixedDeltaTime <= 0.0f)
			return 0;

		accumulator += std::max(deltaTime, 0.0f);
		accumulator = std::min(accumulator, maxCatchUp);

		int steps = 0;
		while (accumulator >= fixedDeltaTime)
		{
			accumulator -= fixedDeltaTime;
			++steps;
		}
		return steps;
	}

} // namespace engine
