// Copyright (c) 2026 Team F
#pragma once

#include <functional>
#include <memory>
#include <string>

#include "engine/components/BehaviourScript.h"

namespace engine
{

/**
 * Maps a name in a level file to a function that creates a BehaviourScript.
 * The game registers its scripts before loading a level.
 */
class ScriptRegistry
{
public:
	using Factory = std::function<std::unique_ptr<BehaviourScript>()>;

	static void Register(const std::string& name, Factory factory);
	static std::unique_ptr<BehaviourScript> Create(const std::string& name);
};

}
