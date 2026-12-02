#include "scripts/HudController.h"

#include <format>

#include <engine/ui/HealthBar.h>
#include <engine/ui/Text.h>

void HudController::SetTargets(engine::HealthBar* healthBar, engine::Text* timerText)
{
	m_healthBar = healthBar;
	m_timerText = timerText;
}

void HudController::OnUpdate(float deltaTime)
{
	m_elapsed += deltaTime;

	// Demo only: slowly drain/refill health so the HUD visibly changes during play.
	// TODO: drive the healthbar from real player health instead of this demo loop.
	if (m_healthBar != nullptr)
	{
		m_healthBar->health -= 5.0f * deltaTime;
		if (m_healthBar->health < 0.0f)
			m_healthBar->health = m_healthBar->maxHealth;
	}

	if (m_timerText != nullptr)
	{
		const int totalSeconds = static_cast<int>(m_elapsed);
		const int minutes = totalSeconds / 60;
		const int seconds = totalSeconds % 60;
		m_timerText->text = std::format("{:02}:{:02}", minutes, seconds);
	}
}
