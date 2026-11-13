#pragma once

#include <engine/components/BehaviourScript.h>

// Beweegt de speler met de pijltjestoetsen of WASD.
// Voorbeeld van een eigen script: erft van BehaviourScript en overschrijft OnUpdate.
class PlayerController : public engine::BehaviourScript
{
	public:
		void OnUpdate(float deltaTime) override;

		float speed = 250.0f; // pixels per seconde
};
