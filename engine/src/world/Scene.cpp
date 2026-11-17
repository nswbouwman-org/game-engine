#include "engine/world/Scene.h"

#include <algorithm>
#include <cstddef>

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

	} // namespace

	Scene::~Scene()
	{
		// Eerst alle OnDestroy-aanroepen, terwijl alle objecten nog bestaan. Daarna pas verwijderen.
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

	void Scene::Update(float deltaTime)
	{
		// Vaste count: objecten die tijdens deze frame worden gemaakt, starten de volgende frame.
		const std::size_t count = m_objects.size();
		for (std::size_t i = 0; i < count; ++i)
		{
			if (!m_objects[i]->m_isMarkedForDestroy)
				m_objects[i]->Update(deltaTime);
		}
	}

	void Scene::Render()
	{
		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		if (renderer == nullptr)
			return;

		// 1. De wereld, gezien vanuit de camera.
		if (m_mainCamera != nullptr)
			renderer->SetWorldView(m_mainCamera->GetWorldPosition(), m_mainCamera->zoom);
		else
			renderer->SetScreenView();

		for (const auto& object : m_objects)
		{
			if (!IsUI(*object))
				object->Render();
		}

		// 2. De UI, in schermpixels en altijd boven de wereld (US08).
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

		// Koppelingen naar objecten die verdwijnen losmaken.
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

} // namespace engine
