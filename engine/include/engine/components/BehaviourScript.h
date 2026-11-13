// Copyright (c) 2026 Team F
#pragma once

#include <string>

#include "engine/world/Component.h"

namespace engine
{

/**
 * Base for game-specific behaviour. Level files pass extra keys to SetProperty.
 */
class BehaviourScript : public Component
{
public:
	virtual void SetProperty(const std::string& key, const std::string& value);
};

}
