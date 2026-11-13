// Copyright (c) 2026 Team F
#pragma once

#include <string>

#include "engine/components/BehaviourScript.h"

namespace game
{

/**
 * Moves the player from WASD or the arrow keys and slides along obstacle colliders.
 */
class PlayerController : public engine::BehaviourScript
{
public:
	void SetProperty(const std::string& key, const std::string& value) override;
	void OnUpdate(float dt) override;

private:
	void MoveAxis(float dx, float dy);

	float speed_ = 220.f;
};

}
