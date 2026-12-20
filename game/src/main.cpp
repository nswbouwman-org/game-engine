// Validation app: demonstrates every engine feature.

#if defined(_DEBUG) && defined(_MSC_VER)
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#include <stdlib.h>
#endif

#include <engine/Engine.h>
#include <engine/core/Logger.h>
#include <engine/input/Input.h>
#include <engine/level/LevelRegistry.h>

#include "levels/CampaignLevels.h"
#include "scenes/AiTestScene.h"
#include "scenes/LevelSelectScene.h"
#include "scenes/MenuScene.h"
#include "scenes/PauseScene.h"
#include "scenes/SaveSlotScene.h"
#include "scenes/SettingsScene.h"
#include "scenes/WinScene.h"
#include "scenes/PhysicsDemoScene.h"

int main()
{
#if defined(_DEBUG) && defined(_MSC_VER)
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

	engine::Engine engine;
	engine::EngineSettings settings;
	settings.windowTitle = "Dungeon Fawler";
	settings.iconPath = "assets/icon.png";
	settings.musicCrossfadeSeconds = 1.5f; // US12: one track fades into the next over 1.5 seconds
	if (!engine.Init(settings))
		return 1;

	// Mapping action -> keys (US03). If it fails, the reason is in the console and actions do not react.
	if (!engine::Input::LoadActions("assets/input.json"))
		engine::Logger::LogWarning("No input actions loaded");

	engine::SceneManager& scenes = engine.GetSceneManager();
	scenes.RegisterScene<MenuScene>("Menu");
	scenes.RegisterScene<PauseScene>("Pause");
	scenes.RegisterScene<WinScene>("Win");
	scenes.RegisterScene<LevelSelectScene>("Levels");
	scenes.RegisterScene<SettingsScene>("Settings");
	scenes.RegisterScene<AiTestScene>("AiTest");
	scenes.RegisterScene<PhysicsDemoScene>("PhysicsDemo");
	scenes.RegisterScene<SaveSlotScene>("Saves");

	engine::LevelRegistry levelRegistry;
	if (!levelRegistry.Load(CampaignLevelsManifest))
	{
		engine::Logger::LogError("Could not load level manifest");
		return 1;
	}

	// US07 + US105: play order and editor CRUD share assets/levels/levels.json.
	RegisterCampaignLevels(scenes, levelRegistry);
	engine.BindLevelEditor(&levelRegistry, CampaignLevelsManifest,
		[&scenes, &levelRegistry]() { RegisterCampaignLevels(scenes, levelRegistry); });

	// Long enough to see the loading screen move while the next level is built.
	scenes.SetLoadingScreenDuration(0.4f);
	scenes.LoadScene("Menu");

	engine.Run(); // runs until the window closes
	engine.Shutdown();
	return 0;
}
