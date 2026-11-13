#pragma once

#include <string>

namespace engine
{

	class GameObject;
	class Scene;

	// Ingame leveleditor (US105). Intern: Engine opent de designmode met een sneltoets.
	class LevelEditor
	{
		public:
			void Toggle();
			bool IsOpen() const;

			// TODO(US105): objecten toevoegen uit een lijst, verplaatsen met de muis en verwijderen.
			GameObject* CreateObject(Scene& scene);
			bool SaveScene(const Scene& scene, const std::string& path); // naar het levelformaat van US01

		private:
			bool m_isOpen = false;
			GameObject* m_selection = nullptr;
	};

} // namespace engine
