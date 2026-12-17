#pragma once

#include <engine/world/Scene.h>

// Shown over the level when the goal is reached or N is pressed. Again restarts, Next continues.
class WinScene : public engine::Scene
{
	public:
		void OnLoad() override;
		void OnStart() override;
		void OnUpdate(float deltaTime) override;

	private:
		bool m_opened = false;
};
