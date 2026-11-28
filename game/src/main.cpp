// Validation app: demonstrates every engine feature.
// This code uses the engine exactly as a game developer would:
// only headers from engine/include, never SFML or Box2D.

#include <engine/Engine.h>
#include <engine/core/Logger.h>
#include <engine/input/Input.h>

#include "scenes/GameplayScene.h"
#include "scenes/InputDemoScene.h"
#include "scenes/MenuScene.h"

int main()
{
	engine::Engine engine;
	if (!engine.Init({ "Validation app", 1280, 720 }))
		return 1;

	// Mapping action -> keys (US03). If it fails, the reason is in the console and actions do not react.
	if (!engine::Input::LoadActions("assets/input.json"))
		engine::Logger::LogWarning("No input actions loaded");

	engine::SceneManager& scenes = engine.GetSceneManager();
	scenes.RegisterScene<MenuScene>("Menu");
	scenes.RegisterScene<GameplayScene>("Gameplay");
	scenes.RegisterScene<InputDemoScene>("InputDemo");
	scenes.LoadScene("Menu");

	engine.Run(); // runs until the window closes
	engine.Shutdown();
	return 0;
}
