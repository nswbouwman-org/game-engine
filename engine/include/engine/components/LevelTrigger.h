#pragma once

#include <functional>
#include <string>

#include "engine/components/Component.h"
#include "engine/core/Point.h"

namespace engine
{

	// The goal of a level (US07). When the object with the target tag (the player by default)
	// reaches the area, the next level starts. Put it on a GameObject at the goal:
	//
	//     auto* goal = CreateGameObject("Goal");
	//     goal->GetTransform().position = { 1500.0f, 360.0f };
	//     goal->AddComponent<engine::LevelTrigger>();
	//
	// The area is centered on the GameObject. The target counts as reached when its position is inside the area.
	// By default the next level in the order of SceneManager::RegisterLevel starts. Set nextLevel to pick a
	// specific one, or onReached to do something else, such as going back to the menu after the last level.
	class LevelTrigger : public Component
	{
		public:
			float width = 64.0f;  // pixels
			float height = 64.0f; // pixels
			std::string targetTag = "Player";
			std::string nextLevel;           // empty: the next level in the order
			std::function<void()> onReached; // when set, this replaces loading a level

			void OnUpdate(float deltaTime) override;

			// TODO(US14 Medium): use the trigger colliders and CollisionEvents of physics instead of this check.

		private:
			bool IsInside(Point position) const;

			bool m_hasTriggered = false; // only once, also when there is no next level
	};

} // namespace engine
