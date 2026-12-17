#include "scripts/VitalHud.h"

#include <string>

#include <engine/ui/HealthBar.h>
#include <engine/world/Scene.h>

#include "scripts/PlayerController.h"

namespace
{

	engine::HealthBar* Bar(engine::Scene& scene, const std::string& name)
	{
		return dynamic_cast<engine::HealthBar*>(scene.FindByName(name));
	}

} // namespace

void VitalHud::OnUpdate(float /*deltaTime*/)
{
	engine::Scene* scene = GetScene();
	if (scene == nullptr)
		return;

	engine::GameObject* player = scene->FindByTag("Player");
	auto* controller = player != nullptr ? player->GetComponent<PlayerController>() : nullptr;
	if (controller == nullptr)
		return;

	if (engine::HealthBar* health = Bar(*scene, "HealthBar"))
	{
		health->health = controller->health;
		health->maxHealth = controller->maxHealth;
	}
	if (engine::HealthBar* stamina = Bar(*scene, "StaminaBar"))
	{
		stamina->health = controller->stamina;
		stamina->maxHealth = controller->maxStamina;
	}
}
