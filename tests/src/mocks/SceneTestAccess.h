#pragma once

#include <engine/world/Scene.h>

namespace engine
{

	// Lets a unit test play one frame of the game loop on a scene, without Engine or a window.
	// Scene declares this class as a friend, so it may call the private frame functions.
	class SceneTestAccess
	{
		public:
			// Step 3 of the game loop: OnStart (first time) and OnUpdate on every component.
			static void Update(Scene& scene, float deltaTime = 0.016f) { scene.Update(deltaTime); }

			// Step 6 of the game loop: draw the scene through the render facade.
			static void Render(Scene& scene) { scene.Render(); }

			// Step 7 of the game loop: clean up what was removed or destroyed during the frame.
			static void EndFrame(Scene& scene) { scene.RemoveDestroyedObjects(); }
	};

} // namespace engine
