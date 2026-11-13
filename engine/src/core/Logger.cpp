// Copyright (c) 2026 Team F
#include "engine/core/Logger.h"

#include <iostream>

namespace engine
{
namespace
{

void WriteLine(const char* level, std::string_view message, std::ostream& stream)
{
	stream << "[engine][" << level << "] " << message << '\n';
	stream.flush();
}

}

void Logger::Log(std::string_view message)
{
	WriteLine("info", message, std::cout);
}

void Logger::LogWarning(std::string_view message)
{
	WriteLine("warning", message, std::cout);
}

void Logger::LogError(std::string_view message)
{
	WriteLine("error", message, std::cerr);
}

}
