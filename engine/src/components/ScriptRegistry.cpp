// Copyright (c) 2026 Team F
#include "engine/components/ScriptRegistry.h"

#include <unordered_map>

namespace engine
{
namespace
{

std::unordered_map<std::string, ScriptRegistry::Factory>& Factories()
{
	static std::unordered_map<std::string, ScriptRegistry::Factory> factories;
	return factories;
}

}

void ScriptRegistry::Register(const std::string& name, Factory factory)
{
	Factories()[name] = std::move(factory);
}

std::unique_ptr<BehaviourScript> ScriptRegistry::Create(const std::string& name)
{
	const auto found = Factories().find(name);
	if (found == Factories().end() || !found->second)
		return nullptr;
	return found->second();
}

}
