// Validation app: demonstrates every engine feature.

#if defined(_DEBUG) && defined(_MSC_VER)
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#include <stdlib.h>
#endif

#include <engine/Engine.h>
#include <engine/core/Logger.h>
#include <engine/input/Input.h>

#include "scenes/ComponentDemoScene.h"
#include "scenes/GameplayScene.h"
#include "scenes/InputDemoScene.h"
#include "scenes/Level1Scene.h"
#include "scenes/Level2Scene.h"
#include "scenes/MenuScene.h"

int main()
{
#if defined(_DEBUG) && defined(_MSC_VER)
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

	engine::Engine engine;
	engine::EngineSettings settings;
	settings.windowTitle = "Validation app";
	settings.iconPath = "assets/icon.png";
	if (!engine.Init(settings))
		return 1;

	// Mapping action -> keys (US03). If it fails, the reason is in the console and actions do not react.
	if (!engine::Input::LoadActions("assets/input.json"))
		engine::Logger::LogWarning("No input actions loaded");

	engine::SceneManager& scenes = engine.GetSceneManager();
	scenes.RegisterScene<MenuScene>("Menu");
	scenes.RegisterScene<GameplayScene>("Gameplay");
	scenes.RegisterScene<InputDemoScene>("InputDemo");
	scenes.RegisterScene<ComponentDemoScene>("ComponentDemo");

	// US07: the order of registration is the order of the levels.
	scenes.RegisterLevel<Level1Scene>("Level1");
	scenes.RegisterLevel<Level2Scene>("Level2");

	scenes.LoadScene("Menu");

	engine.Run(); // runs until the window closes
	engine.Shutdown();
	return 0;
}
