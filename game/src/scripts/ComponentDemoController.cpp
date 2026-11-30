#include "ComponentDemoController.h"

#include <string>
#include <utility>

#include <engine/core/Logger.h>
#include <engine/input/Input.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>

#include "scripts/Rotator.h"

using engine::Input;
using engine::KeyCode;
using engine::Logger;

ComponentDemoController::ComponentDemoController(std::vector<engine::GameObject*> rocks)
	: m_rocks(std::move(rocks))
{
}

void ComponentDemoController::OnStart()
{
	Logger::Log("Component-demo (US05): R = Rotators weghalen, A = Rotators toevoegen, D = steen verwijderen, "
				"Escape = menu");
}

void ComponentDemoController::OnUpdate(float /*deltaTime*/)
{
	// Een frame na Destroy: nu is het object echt weg.
	if (m_logCountNextFrame)
	{
		m_logCountNextFrame = false;
		Logger::Log("Volgende frame: de scene heeft nu " + std::to_string(GetScene()->GetObjectCount()) +
					" objecten (was " + std::to_string(m_countBeforeDestroy) + ")");
	}

	if (Input::GetKeyDown(KeyCode::R))
		RemoveRotators();
	if (Input::GetKeyDown(KeyCode::A))
		AddRotators();
	if (Input::GetKeyDown(KeyCode::D))
		DestroyLastRock();
}

void ComponentDemoController::RemoveRotators()
{
	for (engine::GameObject* rock : m_rocks)
	{
		if (rock->GetComponent<Rotator>() == nullptr)
			continue;

		rock->RemoveComponent<Rotator>();

		// GetComponent ziet het component meteen niet meer, ook al wordt het pas aan het einde
		// van de frame opgeruimd (dan volgt Rotator::OnDestroy in de console).
		const bool stillFound = rock->GetComponent<Rotator>() != nullptr;
		Logger::Log("RemoveComponent<Rotator> op " + rock->name +
					", GetComponent geeft nu: " + (stillFound ? "nog een Rotator" : "nullptr"));
	}
}

void ComponentDemoController::AddRotators()
{
	float speed = 60.0f;
	for (engine::GameObject* rock : m_rocks)
	{
		speed += 60.0f;
		if (rock->GetComponent<Rotator>() != nullptr)
			continue;

		auto* rotator = rock->AddComponent<Rotator>();
		rotator->speed = speed;
		rotator->logLifecycle = true;
		Logger::Log("AddComponent<Rotator> op " + rock->name + " (OnStart volgt vlak voor de eerste update)");
	}
}

void ComponentDemoController::DestroyLastRock()
{
	if (m_rocks.empty())
	{
		Logger::Log("Er zijn geen stenen meer om te verwijderen");
		return;
	}

	engine::GameObject* rock = m_rocks.back();
	m_rocks.pop_back(); // de pointer is na deze frame niet meer geldig

	m_countBeforeDestroy = GetScene()->GetObjectCount();
	GetScene()->Destroy(rock);
	Logger::Log("Destroy(" + rock->name + ") aangevraagd. In deze frame heeft de scene nog " +
				std::to_string(GetScene()->GetObjectCount()) +
				" objecten; opruimen gebeurt aan het einde van de frame");
	m_logCountNextFrame = true;
}
