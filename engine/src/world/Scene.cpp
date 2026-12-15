#include "engine/world/Scene.h"

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

#include "engine/components/Sprite.h"
#include "engine/ui/UIObject.h"
#include "engine/world/Camera.h"
#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		bool IsUI(const GameObject& object)
		{
			return dynamic_cast<const UIObject*>(&object) != nullptr;
		}

		int SpriteOrder(const GameObject& object)
		{
			if (const Sprite* sprite = object.GetComponent<Sprite>())
				return sprite->sortingOrder;
			return 0;
		}

		// An object moves on to the next level when it is persistent itself or hangs below a persistent parent.
		bool IsPersistentInHierarchy(const GameObject& object)
		{
			for (const GameObject* current = &object; current != nullptr; current = current->GetParent())
			{
				if (current->persistent)
					return true;
			}
			return false;
		}

	} // namespace

	Scene::~Scene()
	{
		// Call OnDestroy on all components while objects still exist, then remove them.
		for (const auto& object : m_objects)
			object->DestroyAllComponents();
		m_objects.clear();
	}

	GameObject* Scene::AddGameObject(std::unique_ptr<GameObject> object)
	{
		object->m_scene = this;
		GameObject* result = object.get();
		m_objects.push_back(std::move(object));
		return result;
	}

	void Scene::Destroy(GameObject* object)
	{
		if (object == nullptr || object->m_scene != this)
			return;

		object->m_isMarkedForDestroy = true;
		for (GameObject* child : object->m_children)
			Destroy(child);
	}

	GameObject* Scene::FindByName(const std::string& objectName) const
	{
		for (const auto& object : m_objects)
		{
			if (!object->m_isMarkedForDestroy && object->name == objectName)
				return object.get();
		}
		return nullptr;
	}

	GameObject* Scene::FindByTag(const std::string& objectTag) const
	{
		for (const auto& object : m_objects)
		{
			if (!object->m_isMarkedForDestroy && object->tag == objectTag)
				return object.get();
		}
		return nullptr;
	}

	void Scene::SetMainCamera(Camera* camera)
	{
		m_mainCamera = camera;
	}

	Camera* Scene::GetMainCamera() const
	{
		return m_mainCamera;
	}

	const std::string& Scene::GetName() const
	{
		return m_name;
	}

	SceneManager* Scene::GetSceneManager() const
	{
		return m_sceneManager;
	}

	std::size_t Scene::GetObjectCount() const
	{
		return m_objects.size();
	}

	std::size_t Scene::GetActiveObjectCount() const
	{
		return static_cast<std::size_t>(
			std::count_if(m_objects.begin(), m_objects.end(), [](const std::unique_ptr<GameObject>& object)
				{ return !object->m_isMarkedForDestroy && object->IsActiveInWorld(); }));
  }

	void Scene::SetLevelName(const std::string& levelName)
	{
		m_levelName = levelName;
	}

	const std::string& Scene::GetLevelName() const
	{
		return m_levelName;
	}

	void Scene::SetLevelPath(const std::string& levelPath)
	{
		m_levelPath = levelPath;
	}

	const std::string& Scene::GetLevelPath() const
	{
		return m_levelPath;
	}

	void Scene::SetLevelVersion(int version)
	{
		m_levelVersion = version;
	}

	int Scene::GetLevelVersion() const
	{
		return m_levelVersion;
	}

	void Scene::SetBackground(const Color& color)
	{
		m_background = color;
	}

	const Color& Scene::GetBackground() const
	{
		return m_background;
	}

	void Scene::SetMusic(const std::string& musicPath)
	{
		m_music = musicPath;
	}

	const std::string& Scene::GetMusic() const
	{
		return m_music;
	}

	void Scene::SetMusicVolume(float volume)
	{
		m_musicVolume = volume < 0.0f ? 0.0f : (volume > 1.0f ? 1.0f : volume);
	}

	float Scene::GetMusicVolume() const
	{
		return m_musicVolume;
	}

	void Scene::ClearSpawnPoints()
	{
		m_spawnPoints.clear();
	}

	void Scene::AddSpawnPoint(SpawnPoint spawn)
	{
		m_spawnPoints.push_back(std::move(spawn));
	}

	const SpawnPoint* Scene::FindSpawnPoint(const std::string& spawnName) const
	{
		for (const SpawnPoint& spawn : m_spawnPoints)
		{
			if (spawn.name == spawnName)
				return &spawn;
		}
		return nullptr;
	}

	const std::vector<SpawnPoint>& Scene::GetSpawnPoints() const
	{
		return m_spawnPoints;
	}

	void Scene::Update(float deltaTime)
	{
		// OnStart once, after OnLoad and before the first object update (US02).
		if (!m_hasStarted)
		{
			m_hasStarted = true;
			OnStart();
		}

		// Fixed count: objects created during this frame start updating next frame.
		const std::size_t count = m_objects.size();
		for (std::size_t i = 0; i < count; ++i)
		{
			if (!m_objects[i]->m_isMarkedForDestroy)
				m_objects[i]->Update(deltaTime);
		}

		OnUpdate(deltaTime);
	}

	void Scene::Render()
	{
		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		// 1. World from the camera view.
		if (m_mainCamera != nullptr)
			renderer->SetWorldView(m_mainCamera->GetWorldPosition(), m_mainCamera->zoom);
		else
			renderer->SetScreenView();

		std::vector<GameObject*> world;
		world.reserve(m_objects.size());
		for (const auto& object : m_objects)
		{
			if (!IsUI(*object))
				world.push_back(object.get());
		}
		std::stable_sort(world.begin(), world.end(), [](const GameObject* first, const GameObject* second)
			{
				const int order = SpriteOrder(*first) - SpriteOrder(*second);
				if (order != 0)
					return order < 0;
				return first->GetWorldPosition().y < second->GetWorldPosition().y;
			});
		for (GameObject* object : world)
			object->Render();

		// 2. UI in screen pixels, always above the world (US08).
		renderer->SetScreenView();
		for (const auto& object : m_objects)
		{
			if (IsUI(*object))
				object->Render();
		}
	}

	void Scene::RemoveDestroyedObjects()
	{
		for (const auto& object : m_objects)
		{
			object->RemoveMarkedComponents();

			if (!object->m_isMarkedForDestroy)
				continue;

			object->DestroyAllComponents();
			if (m_mainCamera == object.get())
				m_mainCamera = nullptr;
		}

		// Clear parent/child links to objects that are being removed.
		for (const auto& object : m_objects)
		{
			if (object->m_isMarkedForDestroy)
				continue;
			if (object->m_parent != nullptr && object->m_parent->m_isMarkedForDestroy)
				object->m_parent = nullptr;
			std::erase_if(object->m_children, [](const GameObject* child) { return child->m_isMarkedForDestroy; });
		}

		std::erase_if(
			m_objects, [](const std::unique_ptr<GameObject>& object) { return object->m_isMarkedForDestroy; });
	}

	Scene::PersistentObjects Scene::ExtractPersistentObjects()
	{
		// A persistent object below a normal parent leaves that parent. Otherwise it would keep pointing
		// at an object that is about to be removed. It stays at the same place in the world.
		for (const auto& object : m_objects)
		{
			GameObject* parent = object->m_parent;
			if (object->m_isMarkedForDestroy || !object->persistent || parent == nullptr)
				continue;
			if (IsPersistentInHierarchy(*parent))
				continue;

			object->m_transform.position = object->GetWorldPosition();
			object->SetParent(nullptr);
		}

		PersistentObjects carried;
		std::vector<std::unique_ptr<GameObject>> remaining;
		for (auto& object : m_objects)
		{
			if (!object->m_isMarkedForDestroy && IsPersistentInHierarchy(*object))
				carried.objects.push_back(std::move(object));
			else
				remaining.push_back(std::move(object));
		}
		m_objects = std::move(remaining);

		// The camera only goes along when it is one of the persistent objects (often a child of the player).
		for (const auto& object : carried.objects)
		{
			if (m_mainCamera != nullptr && object.get() == m_mainCamera)
				carried.mainCamera = m_mainCamera;
		}
		m_mainCamera = nullptr;

		return carried;
	}

	void Scene::AdoptPersistentObjects(PersistentObjects carried)
	{
		for (auto& object : carried.objects)
			AddGameObject(std::move(object));

		if (carried.mainCamera != nullptr)
			m_mainCamera = carried.mainCamera;
	}

} // namespace engine
