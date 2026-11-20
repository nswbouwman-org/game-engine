#pragma once

#include <string>

namespace engine
{

	class GameObject;
	class Scene;

	// In-game level editor (US105). Internal: Engine opens design mode via a hotkey.
	class LevelEditor
	{
		public:
			void Toggle();
			bool IsOpen() const;

			// TODO(US105): add objects from a list, move with the mouse, delete.
			GameObject* CreateObject(Scene& scene);
			bool SaveScene(const Scene& scene, const std::string& path); // to the US01 level format

		private:
			bool m_isOpen = false;
			GameObject* m_selection = nullptr;
	};

} // namespace engine