#pragma once

#include <engine/world/Scene.h>

// Drawn over the level (US02). The level stays loaded and does not update until this scene is popped.
class PauseScene : public engine::Scene
{
	public:
		void OnLoad() override;
		void OnUpdate(float deltaTime) override;
		void OnUnload() override;

	private:
		// The opening Escape is still down when this scene starts. The first update ignores it.
		bool m_opened = false;
};
