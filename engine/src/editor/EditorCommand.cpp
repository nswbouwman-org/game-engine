#include "editor/EditorCommand.h"

#include "engine/components/BoxCollider.h"
#include "engine/components/Sprite.h"
#include "engine/world/GameObject.h"
#include "engine/world/Scene.h"

namespace engine
{

	void EditorHistory::TruncateForward()
	{
		if (m_index < m_commands.size())
			m_commands.erase(m_commands.begin() + static_cast<std::ptrdiff_t>(m_index), m_commands.end());
	}

	void EditorHistory::Execute(std::unique_ptr<EditorCommand> command, Scene& scene)
	{
		if (command == nullptr)
			return;
		TruncateForward();
		command->Redo(scene);
		m_commands.push_back(std::move(command));
		m_index = m_commands.size();
	}

	void EditorHistory::Record(std::unique_ptr<EditorCommand> command)
	{
		if (command == nullptr)
			return;
		TruncateForward();
		m_commands.push_back(std::move(command));
		m_index = m_commands.size();
	}

	void EditorHistory::Undo(Scene& scene)
	{
		if (!CanUndo())
			return;
		--m_index;
		m_commands[m_index]->Undo(scene);
	}

	void EditorHistory::Redo(Scene& scene)
	{
		if (!CanRedo())
			return;
		m_commands[m_index]->Redo(scene);
		++m_index;
	}

	void EditorHistory::Clear()
	{
		m_commands.clear();
		m_index = 0;
	}

	bool EditorHistory::CanUndo() const
	{
		return m_index > 0;
	}

	bool EditorHistory::CanRedo() const
	{
		return m_index < m_commands.size();
	}

	namespace
	{
		GameObject* Find(Scene& scene, const std::string& name)
		{
			return scene.FindByName(name);
		}
	} // namespace

	SetTransformCommand::SetTransformCommand(std::string objectName, Point oldPos, float oldRot, Point oldScale,
		Point newPos, float newRot, Point newScale)
		: m_name(std::move(objectName)), m_oldPos(oldPos), m_oldRot(oldRot), m_oldScale(oldScale), m_newPos(newPos),
		  m_newRot(newRot), m_newScale(newScale)
	{
	}

	void SetTransformCommand::Undo(Scene& scene)
	{
		if (GameObject* object = Find(scene, m_name))
		{
			object->GetTransform().position = m_oldPos;
			object->GetTransform().rotation = m_oldRot;
			object->GetTransform().scale = m_oldScale;
		}
	}

	void SetTransformCommand::Redo(Scene& scene)
	{
		if (GameObject* object = Find(scene, m_name))
		{
			object->GetTransform().position = m_newPos;
			object->GetTransform().rotation = m_newRot;
			object->GetTransform().scale = m_newScale;
		}
	}

	SetSpriteCommand::SetSpriteCommand(std::string objectName, std::string oldPath, std::string newPath)
		: m_name(std::move(objectName)), m_oldPath(std::move(oldPath)), m_newPath(std::move(newPath))
	{
	}

	void SetSpriteCommand::Undo(Scene& scene)
	{
		if (GameObject* object = Find(scene, m_name))
		{
			if (Sprite* sprite = object->GetComponent<Sprite>())
				sprite->texturePath = m_oldPath;
		}
	}

	void SetSpriteCommand::Redo(Scene& scene)
	{
		if (GameObject* object = Find(scene, m_name))
		{
			if (Sprite* sprite = object->GetComponent<Sprite>())
				sprite->texturePath = m_newPath;
		}
	}

	ObjectSnapshot CaptureObject(const GameObject& object)
	{
		ObjectSnapshot snapshot;
		snapshot.name = object.name;
		snapshot.tag = object.tag;
		snapshot.position = object.GetTransform().position;
		snapshot.rotation = object.GetTransform().rotation;
		snapshot.scale = object.GetTransform().scale;
		if (const Sprite* sprite = object.GetComponent<Sprite>())
			snapshot.texturePath = sprite->texturePath;
		if (const BoxCollider* collider = object.GetComponent<BoxCollider>())
		{
			snapshot.hasCollider = true;
			snapshot.colliderWidth = collider->width;
			snapshot.colliderHeight = collider->height;
			snapshot.colliderOffset = collider->offset;
		}
		return snapshot;
	}

	GameObject* SpawnFromSnapshot(Scene& scene, const ObjectSnapshot& snapshot)
	{
		GameObject* object = scene.CreateGameObject(snapshot.name);
		object->tag = snapshot.tag;
		object->GetTransform().position = snapshot.position;
		object->GetTransform().rotation = snapshot.rotation;
		object->GetTransform().scale = snapshot.scale;
		if (!snapshot.texturePath.empty())
		{
			Sprite* sprite = object->AddComponent<Sprite>();
			sprite->texturePath = snapshot.texturePath;
		}
		if (snapshot.hasCollider)
		{
			BoxCollider* collider = object->AddComponent<BoxCollider>();
			collider->width = snapshot.colliderWidth;
			collider->height = snapshot.colliderHeight;
			collider->offset = snapshot.colliderOffset;
		}
		return object;
	}

	AddObjectCommand::AddObjectCommand(ObjectSnapshot snapshot) : m_snapshot(std::move(snapshot)) {}

	void AddObjectCommand::Undo(Scene& scene)
	{
		if (GameObject* object = Find(scene, m_snapshot.name))
			scene.Destroy(object);
	}

	void AddObjectCommand::Redo(Scene& scene)
	{
		if (Find(scene, m_snapshot.name) == nullptr)
			SpawnFromSnapshot(scene, m_snapshot);
	}

	DeleteObjectCommand::DeleteObjectCommand(ObjectSnapshot snapshot) : m_snapshot(std::move(snapshot)) {}

	void DeleteObjectCommand::Undo(Scene& scene)
	{
		if (Find(scene, m_snapshot.name) == nullptr)
			SpawnFromSnapshot(scene, m_snapshot);
	}

	void DeleteObjectCommand::Redo(Scene& scene)
	{
		if (GameObject* object = Find(scene, m_snapshot.name))
			scene.Destroy(object);
	}

} // namespace engine
