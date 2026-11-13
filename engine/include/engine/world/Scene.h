// Copyright (c) 2026 Team F
#pragma once

#include <memory>
#include <string>
#include <vector>

#include "engine/core/Color.h"
#include "engine/level/SpawnPoint.h"
#include "engine/world/GameObject.h"

namespace engine
{

class Camera;

/**
 * One loaded level. The scene owns its root GameObjects and the level settings from the file.
 */
class Scene
{
public:
	explicit Scene(std::string name);
	~Scene();

	void AddGameObject(std::unique_ptr<GameObject> object);
	GameObject* FindByName(const std::string& name);
	GameObject* FindByTag(const std::string& tag);

	void Update(float dt);
	void Render();
	void OnLoad();
	void OnUnload();

	const std::string& GetName() const;
	int GetVersion() const;
	void SetVersion(int version);

	const Color& GetBackground() const;
	void SetBackground(const Color& background);

	const std::string& GetMusic() const;
	void SetMusic(const std::string& path);

	void AddSpawn(SpawnPoint spawn);
	const SpawnPoint* FindSpawn(const std::string& name) const;
	const std::vector<SpawnPoint>& GetSpawnPoints() const;

	Camera* GetMainCamera();

	template <typename visitor_type>
	void Visit(visitor_type&& visitor);

	template <typename visitor_type>
	void Visit(visitor_type&& visitor) const;

private:
	std::string name_;
	int version_ = 0;
	Color background_{ 0.20f, 0.36f, 0.22f, 1.f };
	std::string music_;
	std::vector<SpawnPoint> spawn_points_;
	std::vector<std::unique_ptr<GameObject>> objects_;
};

template <typename visitor_type>
void Scene::Visit(visitor_type&& visitor)
{
	for (std::unique_ptr<GameObject>& object : objects_)
		object->Visit(visitor);
}

template <typename visitor_type>
void Scene::Visit(visitor_type&& visitor) const
{
	for (const std::unique_ptr<GameObject>& object : objects_)
		object->Visit(visitor);
}

}
