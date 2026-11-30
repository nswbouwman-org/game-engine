// Validation app: demonstrates every engine feature.
// This code uses the engine exactly as a game developer would:
// only headers from engine/include, never SFML or Box2D.

#include <engine/Engine.h>

#include "scenes/ComponentDemoScene.h"
#include "scenes/GameplayScene.h"
#include "scenes/MenuScene.h"

int main()
{
	engine::Engine engine;
	if (!engine.Init({ "Validation app", 1280, 720 }))
		return 1;

	engine::SceneManager& scenes = engine.GetSceneManager();
	scenes.RegisterScene<MenuScene>("Menu");
	scenes.RegisterScene<GameplayScene>("Gameplay");
	scenes.RegisterScene<ComponentDemoScene>("ComponentDemo");
	scenes.LoadScene("Menu");

	engine.Run(); // runs until the window closes
	engine.Shutdown();
	return 0;
}
