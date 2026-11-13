// Copyright (c) 2026 Team F
#pragma once

#include <memory>
#include <string>

#include "engine/world/Scene.h"

namespace engine
{

/**
 * Result of reading one level file. On failure scene is empty and error names the file and the reason.
 */
struct LevelLoadResult
{
	bool ok = false;
	std::string error;
	std::unique_ptr<Scene> scene;
};

/**
 * Loads a level from JSON. Supported file versions are 0 and 1.
 * Version 1 adds settings: music, background and spawn points. Older files still load.
 */
class LevelLoader
{
public:
	static constexpr int kSupportedVersion = 1;

	[[nodiscard]] static LevelLoadResult LoadFromFile(const std::string& path);
};

}
