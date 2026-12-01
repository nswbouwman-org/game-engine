#pragma once

#include <engine/world/SceneManager.h>

namespace engine
{

	// Lets a unit test play frames of the game loop on a SceneManager, without Engine or a window.
	// SceneManager declares this class as a friend, so it may call the private frame functions.
	class SceneManagerTestAccess
	{
		public:
			// Step 3 of the game loop: OnStart (first time) and OnUpdate on every component.
			static void Update(SceneManager& scenes, float deltaTime = 0.016f) { scenes.Update(deltaTime); }

			// Step 6 of the game loop: draws the active scene, or the loading screen while a level loads.
			static void Render(SceneManager& scenes) { scenes.Render(); }

			// Step 7 of the game loop: clean up, then switch scene or level if one was requested.
			static void EndFrame(SceneManager& scenes, float unscaledDeltaTime = 0.016f)
			{
				scenes.EndFrame(unscaledDeltaTime);
			}

			// One whole frame: Update, Render and EndFrame, in the order Engine::Run uses.
			static void RunFrame(SceneManager& scenes, float deltaTime = 0.016f)
			{
				scenes.Update(deltaTime);
				scenes.Render();
				scenes.EndFrame(deltaTime);
			}
	};

} // namespace engine
