#include "editor/LevelEditor.h"

#include "engine/level/LevelLoader.h"
#include "engine/world/Scene.h"

namespace engine
{

	void LevelEditor::Toggle()
	{
		m_isOpen = !m_isOpen;
		m_selection = nullptr;
	}

	bool LevelEditor::IsOpen() const
	{
		return m_isOpen;
	}

	GameObject* LevelEditor::CreateObject(Scene& scene)
	{
		// TODO(US105): pick a type from a list and add a Sprite.
		return scene.CreateGameObject("NewObject");
	}

	bool LevelEditor::SaveScene(const Scene& scene, const std::string& path)
	{
		// US105 still places objects. Saving already uses the US01 level format.
		return LevelLoader::Save(scene, path);
	}

} // namespace engine