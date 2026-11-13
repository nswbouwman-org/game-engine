// Copyright (c) 2026 Team F
#include "engine/Engine.h"

#include <exception>
#include <filesystem>
#include <string>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "engine/core/Clock.h"
#include "engine/core/Logger.h"
#include "engine/input/KeyCode.h"
#include "facades/AudioFacade.h"
#include "facades/IAudioFacade.h"
#include "facades/IInputFacade.h"
#include "facades/IRenderFacade.h"
#include "facades/InputFacade.h"
#include "facades/RenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{
namespace
{

void SetWorkingDirectoryToExecutable()
{
	std::wstring buffer(32768, L'\0');
	const DWORD length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
	if (length == 0 || length >= buffer.size())
	{
		Logger::LogWarning("Could not resolve the executable directory. Asset paths stay relative to the current directory.");
		return;
	}
	buffer.resize(length);
	const std::filesystem::path executable(buffer);
	std::filesystem::current_path(executable.parent_path());
}

}

Engine::Engine() = default;

Engine::~Engine()
{
	Shutdown();
}

bool Engine::Init()
{
	Shutdown();
	try
	{
		SetWorkingDirectoryToExecutable();
		renderer_ = std::make_unique<RenderFacade>(1280, 720, "Validatie-app");
		if (!renderer_->IsOpen())
		{
			Logger::LogError("The window could not be created.");
			Shutdown();
			return false;
		}
		input_ = std::make_unique<InputFacade>(renderer_->GetWindow());
		audio_ = std::make_unique<AudioFacade>();
		ServiceLocator::Provide<IRenderFacade>(renderer_.get());
		ServiceLocator::Provide<IInputFacade>(input_.get());
		ServiceLocator::Provide<IAudioFacade>(audio_.get());
		is_initialized_ = true;
		return true;
	}
	catch (const std::exception& exception)
	{
		Logger::LogError(std::string("Engine init failed: ") + exception.what());
		Shutdown();
		return false;
	}
}

void Engine::Run()
{
	if (!is_initialized_ || renderer_ == nullptr || input_ == nullptr)
		return;

	Clock clock;
	while (renderer_->IsOpen() && !input_->IsCloseRequested())
	{
		clock.Tick();
		input_->Poll();
		if (input_->GetKey(KeyCode::Escape))
			break;

		scene_manager_.Update(clock.GetDeltaTime());

		Color background{ 0.20f, 0.36f, 0.22f, 1.f };
		if (const Scene* scene = scene_manager_.GetActiveScene())
			background = scene->GetBackground();

		renderer_->BeginFrame(background);
		scene_manager_.Render();
		renderer_->EndFrame();
	}
}

void Engine::Shutdown()
{
	scene_manager_.Unload();
	ServiceLocator::Provide<IInputFacade>(nullptr);
	ServiceLocator::Provide<IAudioFacade>(nullptr);
	ServiceLocator::Provide<IRenderFacade>(nullptr);
	input_.reset();
	audio_.reset();
	renderer_.reset();
	is_initialized_ = false;
}

SceneManager& Engine::GetSceneManager()
{
	return scene_manager_;
}

}
