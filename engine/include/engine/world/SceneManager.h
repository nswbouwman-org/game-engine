// Copyright (c) 2026 Team F
#pragma once

#include <memory>
#include <string>

#include "engine/world/Scene.h"

namespace engine
{

/**
 * Owns the active level. LoadScene reads a JSON level and replaces the previous one.
 * A failed load keeps the current level and reports the reason through Logger.
 */
class SceneManager
{
public:
	bool LoadScene(const std::string& name);
	void Unload();

	Scene* GetActiveScene();
	const Scene* GetActiveScene() const;

	void Update(float dt);
	void Render();

private:
	std::string ResolveLevelPath(const std::string& name) const;

	std::unique_ptr<Scene> active_;
};

}
