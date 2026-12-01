#pragma once

#include <string>

#include <engine/world/Scene.h>

// A region loaded from a JSON level. The menu chooses the file before switching here.
class GameplayScene : public engine::Scene
{
	public:
		void OnLoad() override;

		static void SetLevelPath(const std::string& path);

	private:
		static std::string s_levelPath;
};
