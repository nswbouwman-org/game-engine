#pragma once

#include <engine/components/BehaviourScript.h>

// Moves the player from the actions in assets/input.json.
class PlayerController : public engine::BehaviourScript
{
	public:
		void OnUpdate(float deltaTime) override;

		float speed = 250.0f; // pixels per seconde
};
