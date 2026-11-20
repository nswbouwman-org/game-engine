#include "editor/LevelEditor.h"

#include "engine/core/Logger.h"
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

	bool LevelEditor::SaveScene(const Scene& /*scene*/, const std::string& path)
	{
		// TODO(US105): save in LevelLoader JSON format (US01).
		Logger::LogWarning("LevelEditor::SaveScene is not implemented yet: " + path);
		return false;
	}

} // namespace engine