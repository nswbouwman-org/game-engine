#pragma once

#include <engine/components/BehaviourScript.h>

// Pins this object to the top edge of the camera view, and stretches a ParticleEmitter
// across that edge. Used so level 1 rain falls from the top of the screen.
class ScreenTopFollow : public engine::BehaviourScript
{
	public:
		void OnUpdate(float deltaTime) override;
};
