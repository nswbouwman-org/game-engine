// Copyright (c) 2026 Team F
#pragma once

#include <memory>

#include "engine/world/SceneManager.h"

namespace engine
{

class RenderFacade;
class InputFacade;
class AudioFacade;

/**
 * Entry point for a game. Init opens the window, Run loops until it closes, Shutdown releases the modules.
 */
class Engine
{
public:
	Engine();
	~Engine();

	Engine(const Engine&) = delete;
	Engine& operator=(const Engine&) = delete;

	[[nodiscard]] bool Init();
	void Run();
	void Shutdown();

	SceneManager& GetSceneManager();

private:
	std::unique_ptr<RenderFacade> renderer_;
	std::unique_ptr<InputFacade> input_;
	std::unique_ptr<AudioFacade> audio_;
	SceneManager scene_manager_;
	bool is_initialized_ = false;
};

}
