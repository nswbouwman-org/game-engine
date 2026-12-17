#pragma once

#include <engine/world/Scene.h>

// Three pictures, one after another, then the window closes. Used at the end of level 10.
class JumpscareScene : public engine::Scene
{
	public:
		void OnLoad() override;
		void OnStart() override;
		void OnUpdate(float deltaTime) override;

	private:
		float m_time = 0.0f;
		int m_shown = -1;
};
