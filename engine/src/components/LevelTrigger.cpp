#include "engine/components/LevelTrigger.h"

#include <cmath>

#include "engine/world/GameObject.h"
#include "engine/world/Scene.h"
#include "engine/world/SceneManager.h"

namespace engine
{

	void LevelTrigger::OnUpdate(float /*deltaTime*/)
	{
		// An empty tag would match every object without a tag, so it never triggers.
		if (m_hasTriggered || targetTag.empty())
			return;

		Scene* scene = GetScene();
		if (scene == nullptr || scene->GetSceneManager() == nullptr)
			return;

		const GameObject* target = scene->FindByTag(targetTag);
		if (target == nullptr || !IsInside(target->GetWorldPosition()))
			return;

		m_hasTriggered = true;

		if (onReached)
		{
			onReached();
			return;
		}

		SceneManager* levels = scene->GetSceneManager();
		if (nextLevel.empty())
			levels->LoadNextLevel();
		else
			levels->LoadLevel(nextLevel);
	}

	bool LevelTrigger::IsInside(Point position) const
	{
		const Point center = GetGameObject()->GetWorldPosition();
		return std::abs(position.x - center.x) <= width * 0.5f && std::abs(position.y - center.y) <= height * 0.5f;
	}

} // namespace engine
