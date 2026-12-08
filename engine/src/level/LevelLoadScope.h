#pragma once

namespace engine
{

	// Set on the background thread that loads a scene (US02). LevelLoader then skips SFML audio,
	// which is only used from the main thread. The main thread starts the music after the scene is in place.
	inline thread_local bool g_deferLevelMusic = false;

} // namespace engine
