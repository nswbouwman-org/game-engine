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
		// TODO(US105): type kiezen uit een lijst en een Sprite toevoegen.
		return scene.CreateGameObject("NewObject");
	}

	bool LevelEditor::SaveScene(const Scene& /*scene*/, const std::string& path)
	{
		// TODO(US105): opslaan in het JSON-formaat van LevelLoader (US01).
		Logger::LogWarning("LevelEditor::SaveScene is nog niet geïmplementeerd: " + path);
		return false;
	}

} // namespace engine
