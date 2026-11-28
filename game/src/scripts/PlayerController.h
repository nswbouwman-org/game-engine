#pragma once

#include <engine/components/BehaviourScript.h>

// Moves the player with arrow keys or WASD.
// Example of a custom script: inherits from BehaviourScript and overrides OnUpdate.
class PlayerController : public engine::BehaviourScript
{
	public:
		void OnUpdate(float deltaTime) override;

		float speed = 250.0f; // pixels per seconde
};
