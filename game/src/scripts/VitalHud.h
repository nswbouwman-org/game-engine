#pragma once

#include <engine/components/BehaviourScript.h>

// Copies the player's health, stamina and mana onto the bars in the corner.
class VitalHud : public engine::BehaviourScript
{
	public:
		void OnUpdate(float deltaTime) override;
};
