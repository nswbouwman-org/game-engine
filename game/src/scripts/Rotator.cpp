#include "scripts/Rotator.h"

#include <engine/core/Logger.h>
#include <engine/world/GameObject.h>

void Rotator::OnStart()
{
	if (logLifecycle)
		engine::Logger::Log("Rotator::OnStart op " + GetGameObject()->name);
}

void Rotator::OnUpdate(float deltaTime)
{
	GetTransform().rotation += speed * deltaTime;
}

void Rotator::OnDestroy()
{
	if (logLifecycle)
		engine::Logger::Log("Rotator::OnDestroy op " + GetGameObject()->name);
}
