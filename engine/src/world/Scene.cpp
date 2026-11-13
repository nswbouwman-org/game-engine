// Copyright (c) 2026 Team F
#include "engine/world/Scene.h"

#include <algorithm>
#include <ranges>

#include "engine/components/Sprite.h"
#include "engine/core/Logger.h"
#include "engine/world/Camera.h"
#include "facades/IAudioFacade.h"
#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

Scene::Scene(std::string name)
	: name_(std::move(name))
{
}

Scene::~Scene() = default;

void Scene::AddGameObject(std::unique_ptr<GameObject> object)
{
	if (object == nullptr)
		return;
	object->SetScene(this);
	objects_.push_back(std::move(object));
}

GameObject* Scene::FindByName(const std::string& name)
{
	GameObject* found = nullptr;
	Visit([&found, &name](GameObject& object)
	{
		if (found == nullptr && object.name == name)
			found = &object;
	});
	return found;
}

GameObject* Scene::FindByTag(const std::string& tag)
{
	GameObject* found = nullptr;
	Visit([&found, &tag](GameObject& object)
	{
		if (found == nullptr && object.tag == tag)
			found = &object;
	});
	return found;
}

void Scene::Update(float dt)
{
	const std::size_t count = objects_.size();
	for (std::size_t index = 0; index < count; ++index)
		objects_[index]->Update(dt);
}

void Scene::Render()
{
	IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
	if (renderer == nullptr)
		return;

	if (Camera* camera = GetMainCamera())
	{
		renderer->SetCamera(
			camera->GetWorldPosition(),
			camera->GetWorldRotation(),
			camera->zoom,
			camera->aspectWidth,
			camera->aspectHeight);
	}

	std::vector<Sprite*> sprites;
	Visit([&sprites](GameObject& object)
	{
		if (!object.IsActiveInWorld())
			return;
		Sprite* sprite = object.GetComponent<Sprite>();
		if (sprite != nullptr && sprite->IsActive())
			sprites.push_back(sprite);
	});

	std::ranges::sort(sprites, [](const Sprite* left, const Sprite* right)
	{
		return left->GetGameObject()->GetWorldPosition().y < right->GetGameObject()->GetWorldPosition().y;
	});

	for (Sprite* sprite : sprites)
		sprite->Render();
}

void Scene::OnLoad()
{
	IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>();
	if (audio == nullptr)
		return;
	if (music_.empty())
		audio->StopMusic();
	else
		audio->PlayMusic(music_);
}

void Scene::OnUnload()
{
	if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
		audio->StopMusic();
}

const std::string& Scene::GetName() const
{
	return name_;
}

int Scene::GetVersion() const
{
	return version_;
}

void Scene::SetVersion(int version)
{
	version_ = version;
}

const Color& Scene::GetBackground() const
{
	return background_;
}

void Scene::SetBackground(const Color& background)
{
	background_ = background;
}

const std::string& Scene::GetMusic() const
{
	return music_;
}

void Scene::SetMusic(const std::string& path)
{
	music_ = path;
}

void Scene::AddSpawn(SpawnPoint spawn)
{
	spawn_points_.push_back(std::move(spawn));
}

const SpawnPoint* Scene::FindSpawn(const std::string& name) const
{
	for (const SpawnPoint& spawn : spawn_points_)
	{
		if (spawn.name == name)
			return &spawn;
	}
	return nullptr;
}

const std::vector<SpawnPoint>& Scene::GetSpawnPoints() const
{
	return spawn_points_;
}

Camera* Scene::GetMainCamera()
{
	Camera* camera = nullptr;
	Visit([&camera](GameObject& object)
	{
		if (camera == nullptr)
			camera = dynamic_cast<Camera*>(&object);
	});
	return camera;
}

}
