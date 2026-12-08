#pragma once

#include <engine/components/BehaviourScript.h>
#include <engine/events/Event.h>

// Moves the player from the actions in assets/input.json.
class PlayerController : public engine::BehaviourScript
{
	public:
		void OnStart() override;
		void OnUpdate(float deltaTime) override;
		void OnEvent(const engine::Event& event) override;

		float speed = 250.0f; // pixels per second, before sprinting
		float sprintMultiplier = 1.7f;

		float health = 100.0f;
		float maxHealth = 100.0f;
		float stamina = 100.0f;
		float maxStamina = 100.0f;

		// Mana is not used yet. Nothing spends it, so the bar stays full.
		float mana = 100.0f;
		float maxMana = 100.0f;

	private:
		int m_facingRow = 0; // 0 down, 1 left, 2 right, 3 up, matching the swordsman sheet
};
