#pragma once

#include <engine/world/Scene.h>
#include <engine/world/SceneManager.h>

// Three save slots. New game, load and save share this screen.
enum class SaveSlotMode
{
	NewGame,
	LoadGame,
	SaveGame
};

class SaveSlotScene : public engine::Scene
{
	public:
		static void Open(engine::SceneManager& scenes, SaveSlotMode mode);

		void OnLoad() override;
		void OnUpdate(float deltaTime) override;

	private:
		static SaveSlotMode s_mode;
		bool m_opened = false;
};
