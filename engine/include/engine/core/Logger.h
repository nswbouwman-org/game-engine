// Copyright (c) 2026 Team F
#pragma once

#include <string_view>

namespace engine
{

/**
 * Writes engine messages to the console. Every line is tagged with the engine category.
 */
class Logger
{
public:
	static void Log(std::string_view message);
	static void LogWarning(std::string_view message);
	static void LogError(std::string_view message);
};

}
