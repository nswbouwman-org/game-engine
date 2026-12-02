#pragma once

#include <engine/components/BehaviourScript.h>

namespace engine
{
	class HealthBar;
	class Text;
}

class HudController : public engine::BehaviourScript
{
	public:
		void SetTargets(engine::HealthBar* healthBar, engine::Text* timerText);

		void OnUpdate(float deltaTime) override;

	private:
		engine::HealthBar* m_healthBar = nullptr;
		engine::Text* m_timerText = nullptr;

		float m_elapsed = 0.0f;
};
