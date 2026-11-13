// Copyright (c) 2026 Team F
#include <memory>
#include <string>

#include "engine/Engine.h"
#include "engine/components/ScriptRegistry.h"
#include "engine/core/Logger.h"

#include "CameraFollow.h"
#include "PlayerController.h"

int main(int argc, char** argv)
{
	engine::ScriptRegistry::Register("PlayerController", []()
	{
		return std::make_unique<game::PlayerController>();
	});
	engine::ScriptRegistry::Register("CameraFollow", []()
	{
		return std::make_unique<game::CameraFollow>();
	});

	engine::Engine app;
	if (!app.Init())
		return 1;

	const std::string level = argc > 1 ? argv[1] : "forest";
	if (!app.GetSceneManager().LoadScene(level))
		engine::Logger::LogError("Could not start level '" + level + "'. The window stays open so the message above remains visible.");

	app.Run();
	app.Shutdown();
	return 0;
}
