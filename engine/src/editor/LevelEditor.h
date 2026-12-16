#pragma once

#include <string>
#include <vector>

#include "editor/EditorCommand.h"
#include "editor/EditorLevelCrud.h"
#include "editor/EditorPalette.h"
#include "editor/EditorUi.h"
#include "engine/core/Point.h"

namespace engine
{

	class GameObject;
	class IRenderFacade;
	class Scene;
	class SceneManager;

	// In-game level editor (US105). Internal: Engine opens design mode via F3.
	class LevelEditor
	{
		public:
			using RebindLevelsFn = EditorLevelCrud::RebindLevelsFn;

			LevelEditor();

			void Toggle(Scene* scene);
			bool IsOpen() const;

			void Bind(SceneManager* scenes, LevelRegistry* registry, const std::string& manifestPath,
				RebindLevelsFn rebindLevels);

			void Update(Scene& scene, float deltaTime);
			void Render(const Scene& scene) const;

			GameObject* CreateObject(Scene& scene, Point worldPosition);
			bool SaveScene(const Scene& scene, const std::string& path);

		private:
			bool IsEditable(const GameObject& object) const;
			GameObject* PickObject(Scene& scene, Point world) const;
			void ClearSelection();
			void SetSelection(GameObject* object);
			void DetachCamera(Scene& scene);
			void ReattachCamera(Scene& scene);
			void PanCamera(Scene& scene, float deltaTime);
			void HandleHotkeys(Scene& scene);
			void HandleMouse(Scene& scene);
			void PlacePaletteItem(Scene& scene, Point world);
			void DeleteSelection(Scene& scene);
			void AdjustSelection(Scene& scene, float dx, float dy, float dRot);
			void AdjustScale(Scene& scene, float factor);
			void ApplyPaletteSprite(Scene& scene);
			std::string UniqueObjectName(Scene& scene, const std::string& base) const;
			void DrawPanel(Point windowSize) const;

			bool m_isOpen = false;
			GameObject* m_selection = nullptr;
			GameObject* m_cameraFollowParent = nullptr;
			bool m_dragging = false;
			Point m_dragStartWorld{};
			Point m_dragOriginPos{};
			bool m_placeMode = false;
			EditorHistory m_history;
			EditorPalette m_palette;
			EditorLevelCrud m_crud;
			mutable std::vector<HitRect> m_uiHits;
	};

} // namespace engine
