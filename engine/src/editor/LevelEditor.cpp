#include "editor/LevelEditor.h"

#include <algorithm>
#include <cmath>
#include <format>

#include "editor/EditorMath.h"
#include "engine/components/BoxCollider.h"
#include "engine/components/Sprite.h"
#include "engine/input/Input.h"
#include "engine/input/KeyCode.h"
#include "engine/input/MouseButton.h"
#include "engine/level/LevelLoader.h"
#include "engine/ui/UIObject.h"
#include "engine/world/Camera.h"
#include "engine/world/GameObject.h"
#include "engine/world/Scene.h"
#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	LevelEditor::LevelEditor() = default;

	void LevelEditor::Toggle(Scene* scene)
	{
		m_isOpen = !m_isOpen;
		ClearSelection();
		m_dragging = false;
		m_placeMode = false;
		if (m_isOpen)
		{
			m_palette.Refresh();
			if (scene != nullptr)
				DetachCamera(*scene);
		}
		else
		{
			if (scene != nullptr)
				ReattachCamera(*scene);
			m_history.Clear();
		}
	}

	void LevelEditor::DetachCamera(Scene& scene)
	{
		Camera* camera = scene.GetMainCamera();
		if (camera == nullptr)
		{
			m_cameraFollowParent = nullptr;
			return;
		}

		m_cameraFollowParent = camera->GetParent();
		const Point world = camera->GetWorldPosition();
		camera->SetParent(nullptr);
		camera->GetTransform().position = world;
	}

	void LevelEditor::ReattachCamera(Scene& scene)
	{
		Camera* camera = scene.GetMainCamera();
		if (camera == nullptr)
		{
			m_cameraFollowParent = nullptr;
			return;
		}

		GameObject* parent = m_cameraFollowParent;
		m_cameraFollowParent = nullptr;
		if (parent == nullptr)
			return;
		if (scene.FindByName(parent->name) != parent)
			return;

		const Point world = camera->GetWorldPosition();
		const Point parentWorld = parent->GetWorldPosition();
		camera->SetParent(parent);
		camera->GetTransform().position = { world.x - parentWorld.x, world.y - parentWorld.y };
	}

	void LevelEditor::PanCamera(Scene& scene, float deltaTime)
	{
		if (Input::GetKey(KeyCode::LControl))
			return;

		Camera* camera = scene.GetMainCamera();
		if (camera == nullptr)
			return;

		Point direction{};
		if (Input::GetKey(KeyCode::A))
			direction.x -= 1.0f;
		if (Input::GetKey(KeyCode::D))
			direction.x += 1.0f;
		if (Input::GetKey(KeyCode::W))
			direction.y -= 1.0f;
		if (Input::GetKey(KeyCode::S))
			direction.y += 1.0f;

		const float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
		if (length <= 0.0f)
			return;

		direction.x /= length;
		direction.y /= length;

		constexpr float PanSpeed = 500.0f;
		Point& position = camera->GetTransform().position;
		position.x += direction.x * PanSpeed * deltaTime;
		position.y += direction.y * PanSpeed * deltaTime;
	}

	bool LevelEditor::IsOpen() const
	{
		return m_isOpen;
	}

	void LevelEditor::Bind(SceneManager* scenes, LevelRegistry* registry, const std::string& manifestPath,
		RebindLevelsFn rebindLevels)
	{
		m_crud.Bind(scenes, registry, manifestPath, std::move(rebindLevels));
	}

	bool LevelEditor::IsEditable(const GameObject& object) const
	{
		if (dynamic_cast<const UIObject*>(&object) != nullptr)
			return false;
		if (object.tag == "Player" || object.persistent)
			return false;
		if (object.name.rfind("EditorUI_", 0) == 0)
			return false;
		if (object.name == "LevelControls" || object.name == "LevelTitle" || object.name == "LevelHelp")
			return false;
		if (object.GetParent() != nullptr && object.GetParent()->tag == "Player")
			return false;
		return true;
	}

	void LevelEditor::ClearSelection()
	{
		m_selection = nullptr;
	}

	void LevelEditor::SetSelection(GameObject* object)
	{
		m_selection = object;
	}

	GameObject* LevelEditor::PickObject(Scene& scene, Point world) const
	{
		GameObject* best = nullptr;
		scene.ForEachGameObject(
			[this, world, &best](GameObject& object)
			{
				if (!IsEditable(object))
					return;

				float halfW = 24.0f;
				float halfH = 24.0f;
				Point center = object.GetWorldPosition();
				if (const BoxCollider* collider = object.GetComponent<BoxCollider>())
				{
					halfW = collider->width * 0.5f * std::abs(object.GetTransform().scale.x);
					halfH = collider->height * 0.5f * std::abs(object.GetTransform().scale.y);
					center.x += collider->offset.x;
					center.y += collider->offset.y;
				}
				else
				{
					halfW *= std::abs(object.GetTransform().scale.x);
					halfH *= std::abs(object.GetTransform().scale.y);
				}

				if (!editor_math::PointInAabb(world, center, halfW, halfH))
					return;
				best = &object;
			});
		return best;
	}

	std::string LevelEditor::UniqueObjectName(Scene& scene, const std::string& base) const
	{
		if (scene.FindByName(base) == nullptr)
			return base;
		for (int i = 2; i < 10000; ++i)
		{
			const std::string candidate = base + "_" + std::to_string(i);
			if (scene.FindByName(candidate) == nullptr)
				return candidate;
		}
		return base + "_x";
	}

	GameObject* LevelEditor::CreateObject(Scene& scene, Point worldPosition)
	{
		const PaletteEntry* entry = m_palette.Current();
		if (entry == nullptr)
			return nullptr;

		ObjectSnapshot snapshot;
		snapshot.name = UniqueObjectName(scene, entry->defaultName);
		snapshot.tag = entry->tag;
		snapshot.position = worldPosition;
		snapshot.texturePath = entry->texturePath;
		snapshot.hasCollider = entry->hasCollider;
		snapshot.colliderWidth = entry->colliderWidth;
		snapshot.colliderHeight = entry->colliderHeight;
		snapshot.colliderOffset = entry->colliderOffset;
		m_history.Execute(std::make_unique<AddObjectCommand>(snapshot), scene);
		GameObject* created = scene.FindByName(snapshot.name);
		SetSelection(created);
		return created;
	}

	bool LevelEditor::SaveScene(const Scene& scene, const std::string& path)
	{
		return LevelLoader::Save(scene, path);
	}

	void LevelEditor::PlacePaletteItem(Scene& scene, Point world)
	{
		CreateObject(scene, world);
		m_placeMode = false;
	}

	void LevelEditor::DeleteSelection(Scene& scene)
	{
		if (m_selection == nullptr)
			return;
		ObjectSnapshot snapshot = CaptureObject(*m_selection);
		ClearSelection();
		m_history.Execute(std::make_unique<DeleteObjectCommand>(snapshot), scene);
	}

	void LevelEditor::AdjustSelection(Scene& scene, float dx, float dy, float dRot)
	{
		if (m_selection == nullptr)
			return;
		Transform& transform = m_selection->GetTransform();
		const Point oldPos = transform.position;
		const float oldRot = transform.rotation;
		const Point oldScale = transform.scale;
		const Point newPos{ oldPos.x + dx, oldPos.y + dy };
		const float newRot = oldRot + dRot;
		transform.position = newPos;
		transform.rotation = newRot;
		m_history.Record(std::make_unique<SetTransformCommand>(
			m_selection->name, oldPos, oldRot, oldScale, newPos, newRot, oldScale));
		(void)scene;
	}

	void LevelEditor::AdjustScale(Scene& /*scene*/, float factor)
	{
		if (m_selection == nullptr || factor <= 0.0f)
			return;

		Transform& transform = m_selection->GetTransform();
		const Point oldPos = transform.position;
		const float oldRot = transform.rotation;
		const Point oldScale = transform.scale;
		Point newScale{ oldScale.x * factor, oldScale.y * factor };

		constexpr float MinScale = 0.1f;
		constexpr float MaxScale = 20.0f;
		newScale.x = std::clamp(newScale.x, MinScale, MaxScale);
		newScale.y = std::clamp(newScale.y, MinScale, MaxScale);
		if (std::abs(newScale.x - oldScale.x) < 0.0001f && std::abs(newScale.y - oldScale.y) < 0.0001f)
			return;

		transform.scale = newScale;
		m_history.Record(std::make_unique<SetTransformCommand>(
			m_selection->name, oldPos, oldRot, oldScale, oldPos, oldRot, newScale));
	}

	void LevelEditor::ApplyPaletteSprite(Scene& /*scene*/)
	{
		if (m_selection == nullptr)
			return;
		const PaletteEntry* entry = m_palette.Current();
		Sprite* sprite = m_selection->GetComponent<Sprite>();
		if (entry == nullptr || sprite == nullptr)
			return;

		if (sprite->texturePath == entry->texturePath)
			return;

		const std::string oldPath = sprite->texturePath;
		sprite->texturePath = entry->texturePath;
		m_history.Record(std::make_unique<SetSpriteCommand>(m_selection->name, oldPath, entry->texturePath));
	}

	void LevelEditor::HandleHotkeys(Scene& scene)
	{
		if (!m_isOpen)
			return;

		const bool ctrl = Input::GetKey(KeyCode::LControl);

		if (ctrl && Input::GetKeyDown(KeyCode::S))
		{
			std::string path = scene.GetLevelPath();
			if (path.empty())
				path = "assets/levels/" + scene.GetName() + ".json";
			SaveScene(scene, path);
		}
		if (ctrl && Input::GetKeyDown(KeyCode::Z))
		{
			ClearSelection();
			m_history.Undo(scene);
		}
		if (ctrl && Input::GetKeyDown(KeyCode::Y))
		{
			ClearSelection();
			m_history.Redo(scene);
		}
		if (ctrl && Input::GetKeyDown(KeyCode::N))
			m_crud.CreateNewLevel(scene);
		if (ctrl && Input::GetKeyDown(KeyCode::Delete))
			m_crud.DeleteCurrentLevel(scene);
		if (ctrl && Input::GetKeyDown(KeyCode::Up))
			m_crud.ReorderCurrentLevel(scene, -1);
		if (ctrl && Input::GetKeyDown(KeyCode::Down))
			m_crud.ReorderCurrentLevel(scene, 1);

		if (Input::GetKeyDown(KeyCode::Delete))
			DeleteSelection(scene);
	}

	void LevelEditor::HandleMouse(Scene& scene)
	{
		if (!m_isOpen)
			return;

		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		Camera* camera = scene.GetMainCamera();
		if (renderer == nullptr || camera == nullptr)
			return;

		const Point mouse = Input::GetMousePosition();
		const Point window = renderer->GetWindowSize();

		const float wheel = Input::GetMouseWheelDelta();
		if (wheel != 0.0f && mouse.x < editor_ui::LeftPanelWidth)
			m_palette.ScrollBy(-static_cast<int>(std::lround(wheel)));

		int hitId = 0;
		if (Input::GetMouseButtonDown(MouseButton::Left) && editor_ui::HitTest(m_uiHits, mouse, hitId))
		{
			if (hitId >= editor_ui::PaletteHitBase && hitId < editor_ui::PaletteHitBase + m_palette.Count())
			{
				m_palette.Select(hitId - editor_ui::PaletteHitBase);
				if (m_selection != nullptr)
				{
					ApplyPaletteSprite(scene);
					m_placeMode = false;
				}
				else
					m_placeMode = true;
			}
			else if (hitId == 1)
				AdjustSelection(scene, -8.0f, 0.0f, 0.0f);
			else if (hitId == 2)
				AdjustSelection(scene, 8.0f, 0.0f, 0.0f);
			else if (hitId == 3)
				AdjustSelection(scene, 0.0f, -8.0f, 0.0f);
			else if (hitId == 4)
				AdjustSelection(scene, 0.0f, 8.0f, 0.0f);
			else if (hitId == 5)
				AdjustSelection(scene, 0.0f, 0.0f, -5.0f);
			else if (hitId == 6)
				AdjustSelection(scene, 0.0f, 0.0f, 5.0f);
			else if (hitId == 8)
				AdjustScale(scene, 0.9f);
			else if (hitId == 9)
				AdjustScale(scene, 1.1f);
			return;
		}

		if (mouse.x < 220.0f || mouse.x > window.x - 240.0f)
			return;

		const Point world = editor_math::ScreenToWorld(mouse, window, *camera);

		if (Input::GetMouseButtonDown(MouseButton::Left))
		{
			if (m_placeMode)
			{
				PlacePaletteItem(scene, world);
				return;
			}

			GameObject* hit = PickObject(scene, world);
			SetSelection(hit);
			if (hit != nullptr)
			{
				m_dragging = true;
				m_dragStartWorld = world;
				m_dragOriginPos = hit->GetTransform().position;
			}
		}

		if (m_dragging && m_selection != nullptr && Input::GetMouseButton(MouseButton::Left))
		{
			const Point delta{ world.x - m_dragStartWorld.x, world.y - m_dragStartWorld.y };
			m_selection->GetTransform().position = { m_dragOriginPos.x + delta.x, m_dragOriginPos.y + delta.y };
		}

		if (m_dragging && Input::GetMouseButtonUp(MouseButton::Left))
		{
			if (m_selection != nullptr)
			{
				const Transform& transform = m_selection->GetTransform();
				const Point to = transform.position;
				if (std::abs(to.x - m_dragOriginPos.x) > 0.01f || std::abs(to.y - m_dragOriginPos.y) > 0.01f)
				{
					m_history.Record(std::make_unique<SetTransformCommand>(m_selection->name, m_dragOriginPos,
						transform.rotation, transform.scale, to, transform.rotation, transform.scale));
				}
			}
			m_dragging = false;
		}
	}

	void LevelEditor::Update(Scene& scene, float deltaTime)
	{
		if (!m_isOpen)
			return;

		if (m_palette.Empty())
			m_palette.Refresh();

		if (m_selection != nullptr && scene.FindByName(m_selection->name) != m_selection)
			m_selection = nullptr;

		PanCamera(scene, deltaTime);
		HandleHotkeys(scene);
		HandleMouse(scene);
	}

	void LevelEditor::DrawPanel(Point windowSize) const
	{
		using namespace editor_ui;

		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		m_uiHits.clear();
		renderer->SetScreenView();

		renderer->DrawRect({ 0.0f, 0.0f }, { LeftPanelWidth, windowSize.y }, PanelBg);
		renderer->DrawRect({ windowSize.x - 230.0f, 0.0f }, { 230.0f, windowSize.y }, PanelBg);

		renderer->DrawText("DESIGN MODE", FontPath, 22, { 16.0f, 12.0f }, Accent);
		renderer->DrawText("F3 exit", FontPath, 14, { 16.0f, 40.0f }, PanelFg);
		renderer->DrawText("WASD pan camera", FontPath, 14, { 16.0f, 58.0f }, PanelFg);
		renderer->DrawText("palette: place / set sprite", FontPath, 14, { 16.0f, 76.0f }, PanelFg);
		renderer->DrawText("Ctrl+S save  Z/Y undo", FontPath, 14, { 16.0f, 94.0f }, PanelFg);
		renderer->DrawText("Del/Backspace object", FontPath, 14, { 16.0f, 112.0f }, PanelFg);
		renderer->DrawText("Ctrl+N new level", FontPath, 14, { 16.0f, 130.0f }, PanelFg);
		renderer->DrawText("Ctrl+Del remove level", FontPath, 14, { 16.0f, 148.0f }, PanelFg);
		renderer->DrawText("Ctrl+Up/Down reorder", FontPath, 14, { 16.0f, 166.0f }, PanelFg);

		m_palette.Draw(*renderer, m_uiHits, windowSize.y);

		const float rx = windowSize.x - 214.0f;
		renderer->DrawText("Properties", FontPath, 18, { rx, 12.0f }, Accent);
		if (m_selection == nullptr)
		{
			renderer->DrawText("(no selection)", FontPath, 14, { rx, 40.0f }, PanelFg);
			return;
		}

		const Transform& t = m_selection->GetTransform();
		renderer->DrawText(m_selection->name, FontPath, 16, { rx, 40.0f }, PanelFg);
		DrawAxisRow(*renderer, m_uiHits, rx, 70.0f, std::format("X {:.0f}", t.position.x), 1, 2);
		DrawAxisRow(*renderer, m_uiHits, rx, 100.0f, std::format("Y {:.0f}", t.position.y), 3, 4);
		DrawAxisRow(*renderer, m_uiHits, rx, 130.0f, std::format("Rot {:.0f}", t.rotation), 5, 6);
		DrawAxisRow(*renderer, m_uiHits, rx, 160.0f, std::format("Scale {:.2f}", t.scale.x), 8, 9);

		std::string spritePath = "(none)";
		if (const Sprite* sprite = m_selection->GetComponent<Sprite>())
			spritePath = sprite->texturePath;
		renderer->DrawText("Sprite:", FontPath, 14, { rx, 200.0f }, PanelFg);
		renderer->DrawText(spritePath, FontPath, 12, { rx, 220.0f }, PanelFg);
		renderer->DrawText("(pick in palette)", FontPath, 12, { rx, 242.0f }, PanelFg);
	}

	void LevelEditor::Render(const Scene& scene) const
	{
		if (!m_isOpen)
			return;

		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		DrawPanel(renderer->GetWindowSize());
		(void)scene;
	}

} // namespace engine
