#pragma once

#include <memory>
#include <string>
#include <vector>

#include "engine/core/Point.h"

namespace engine
{

	class Scene;
	class GameObject;

	// One reversible editor action (US105).
	class EditorCommand
	{
		public:
			virtual ~EditorCommand() = default;
			virtual void Undo(Scene& scene) = 0;
			virtual void Redo(Scene& scene) = 0;
	};

	class EditorHistory
	{
		public:
			// Applies Redo, then stores the command.
			void Execute(std::unique_ptr<EditorCommand> command, Scene& scene);
			// Stores a command that was already applied (e.g. a finished drag).
			void Record(std::unique_ptr<EditorCommand> command);
			void Undo(Scene& scene);
			void Redo(Scene& scene);
			void Clear();
			bool CanUndo() const;
			bool CanRedo() const;

		private:
			void TruncateForward();

			std::vector<std::unique_ptr<EditorCommand>> m_commands;
			std::size_t m_index = 0; // next push slot; undo goes to index-1
	};

	// Position, rotation and/or scale change (drag, property panel, scale buttons).
	class SetTransformCommand : public EditorCommand
	{
		public:
			SetTransformCommand(std::string objectName, Point oldPos, float oldRot, Point oldScale, Point newPos,
				float newRot, Point newScale);
			void Undo(Scene& scene) override;
			void Redo(Scene& scene) override;

		private:
			std::string m_name;
			Point m_oldPos;
			float m_oldRot = 0.0f;
			Point m_oldScale{ 1.0f, 1.0f };
			Point m_newPos;
			float m_newRot = 0.0f;
			Point m_newScale{ 1.0f, 1.0f };
	};

	class SetSpriteCommand : public EditorCommand
	{
		public:
			SetSpriteCommand(std::string objectName, std::string oldPath, std::string newPath);
			void Undo(Scene& scene) override;
			void Redo(Scene& scene) override;

		private:
			std::string m_name;
			std::string m_oldPath;
			std::string m_newPath;
	};

	// Snapshot of a placeable object for add/delete undo.
	struct ObjectSnapshot
	{
			std::string name;
			std::string tag;
			Point position{};
			float rotation = 0.0f;
			Point scale{ 1.0f, 1.0f };
			std::string texturePath;
			bool hasCollider = false;
			float colliderWidth = 32.0f;
			float colliderHeight = 32.0f;
			Point colliderOffset{};
	};

	ObjectSnapshot CaptureObject(const GameObject& object);
	GameObject* SpawnFromSnapshot(Scene& scene, const ObjectSnapshot& snapshot);

	class AddObjectCommand : public EditorCommand
	{
		public:
			explicit AddObjectCommand(ObjectSnapshot snapshot);
			void Undo(Scene& scene) override;
			void Redo(Scene& scene) override;

		private:
			ObjectSnapshot m_snapshot;
	};

	class DeleteObjectCommand : public EditorCommand
	{
		public:
			explicit DeleteObjectCommand(ObjectSnapshot snapshot);
			void Undo(Scene& scene) override;
			void Redo(Scene& scene) override;

		private:
			ObjectSnapshot m_snapshot;
	};

} // namespace engine
