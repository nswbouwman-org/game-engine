// Copyright (c) 2026 Team F
#pragma once

#include <string>

#include "engine/components/BehaviourScript.h"

namespace game
{

/**
 * Keeps the camera on the first object with the given tag. The level file chooses the tag.
 */
class CameraFollow : public engine::BehaviourScript
{
public:
	void SetProperty(const std::string& key, const std::string& value) override;
	void OnUpdate(float dt) override;

private:
	std::string target_tag_ = "Player";
};

}
