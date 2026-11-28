// Validatie-app: laat elke feature van de engine zien.
// Deze code gebruikt de engine precies zoals een gamedeveloper dat zou doen:
// alleen headers uit engine/include, nooit SFML of Box2D.

#include <engine/Engine.h>

#include "scenes/ComponentDemoScene.h"
#include "scenes/GameplayScene.h"
#include "scenes/MenuScene.h"

int main()
{
	engine::Engine engine;
	if (!engine.Init({ "Validatie-app", 1280, 720 }))
		return 1;

	engine::SceneManager& scenes = engine.GetSceneManager();
	scenes.RegisterScene<MenuScene>("Menu");
	scenes.RegisterScene<GameplayScene>("Gameplay");
	scenes.RegisterScene<ComponentDemoScene>("ComponentDemo");
	scenes.LoadScene("Menu");

	engine.Run(); // draait tot het venster sluit
	engine.Shutdown();
	return 0;
}
