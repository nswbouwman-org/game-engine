#pragma once

#include <engine/components/BehaviourScript.h>
#include <engine/core/Point.h>

// Makes a guard (US13) look like it walks: the walk animation while it moves, and the sheet row
// of the direction it moves in. Where it walks to is decided by the AIStateMachine.
class GuardController : public engine::BehaviourScript
{
	public:
		void OnStart() override;
		void OnUpdate(float deltaTime) override;

	private:
		engine::Point m_lastPosition;
		int m_facingRow = 0; // 0 down, 1 left, 2 right, 3 up, the same sheet as the player
};
