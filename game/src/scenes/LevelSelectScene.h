#pragma once

#include <vector>

#include <engine/world/Scene.h>

namespace engine
{

	class Button;
	class GameObject;
	class Image;

} // namespace engine

// Nine doors per page. A finished level shows stars, an open one an arrow, a locked one a lock.
// An empty circle on the last page stays dark. Back returns to the pause menu.
class LevelSelectScene : public engine::Scene
{
	public:
		void OnLoad() override;
		void OnUpdate(float deltaTime) override;

	private:
		struct Slot
		{
				engine::Image* dark = nullptr;
				engine::Image* door = nullptr;
				engine::Image* stars = nullptr;
				engine::Image* arrow = nullptr;
				engine::Image* lock = nullptr;
				engine::Button* hit = nullptr;
				float centerX = 0.0f;
				float centerY = 0.0f;
		};

		void ShowPage(int page);

		Slot m_slots[9]{};
		std::vector<engine::GameObject*> m_digits;
		engine::Button* m_previous = nullptr;
		engine::Button* m_next = nullptr;
		int m_page = 0;
};
