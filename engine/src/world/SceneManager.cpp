// Copyright (c) 2026 Team F
#include "engine/world/SceneManager.h"

#include <filesystem>

#include "engine/core/Logger.h"
#include "engine/level/LevelLoader.h"

namespace engine
{

bool SceneManager::LoadScene(const std::string& name)
{
	const std::string path = ResolveLevelPath(name);
	LevelLoadResult loaded = LevelLoader::LoadFromFile(path);
	if (!loaded.ok || loaded.scene == nullptr)
	{
		Logger::LogError(loaded.error.empty()
			? "Level file is invalid: " + path + " (unknown error)"
			: loaded.error);
		return false;
	}

	if (active_ != nullptr)
		active_->OnUnload();
	active_ = std::move(loaded.scene);
	active_->OnLoad();
	Logger::Log("Loaded level '" + active_->GetName() + "' from " + path);
	return true;
}

void SceneManager::Unload()
{
	if (active_ != nullptr)
	{
		active_->OnUnload();
		active_.reset();
	}
}

Scene* SceneManager::GetActiveScene()
{
	return active_.get();
}

const Scene* SceneManager::GetActiveScene() const
{
	return active_.get();
}

void SceneManager::Update(float dt)
{
	if (active_ != nullptr)
		active_->Update(dt);
}

void SceneManager::Render()
{
	if (active_ != nullptr)
		active_->Render();
}

std::string SceneManager::ResolveLevelPath(const std::string& name) const
{
	const std::filesystem::path direct(name);
	if (std::filesystem::exists(direct))
		return direct.string();

	std::filesystem::path file_name(name);
	if (file_name.extension() != ".json")
		file_name += ".json";
	return (std::filesystem::path("assets") / "levels" / file_name).string();
}

}
