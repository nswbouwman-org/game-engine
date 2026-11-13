// Copyright (c) 2026 Team F
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "engine/components/BoxCollider.h"
#include "engine/components/ScriptRegistry.h"
#include "engine/components/Sprite.h"
#include "engine/core/Logger.h"
#include "engine/level/LevelLoader.h"
#include "engine/world/Camera.h"
#include "engine/world/GameObject.h"

namespace
{

int g_failed = 0;

void Expect(bool condition, const char* expression, const char* file, int line)
{
	if (condition)
		return;
	std::cerr << file << "(" << line << "): failed: " << expression << '\n';
	++g_failed;
}

#define EXPECT(condition) ::Expect(static_cast<bool>(condition), #condition, __FILE__, __LINE__)

class DummyScript : public engine::BehaviourScript
{
public:
	void SetProperty(const std::string& key, const std::string& value) override
	{
		if (key == "label")
			label = value;
	}

	std::string label;
};

std::filesystem::path TestDirectory()
{
	const std::filesystem::path directory = std::filesystem::temp_directory_path() / "game-engine-us01";
	std::filesystem::create_directories(directory);
	return directory;
}

void WriteFile(const std::filesystem::path& path, const std::string& contents)
{
	std::ofstream stream(path, std::ios::binary);
	stream << contents;
}

void TestWorldTransform()
{
	engine::GameObject parent;
	parent.GetTransform().position = { 100.f, 200.f };
	parent.GetTransform().rotation = 90.f;

	auto child = std::make_unique<engine::GameObject>();
	engine::GameObject* child_pointer = child.get();
	child->GetTransform().position = { 10.f, 0.f };
	parent.AddChild(std::move(child));

	const engine::Point world = child_pointer->GetWorldPosition();
	EXPECT(world.x > 99.f && world.x < 101.f);
	EXPECT(world.y > 209.f && world.y < 211.f);
	EXPECT(child_pointer->GetWorldRotation() > 89.f && child_pointer->GetWorldRotation() < 91.f);
}

void TestLoadsLevelContents()
{
	engine::ScriptRegistry::Register("DummyScript", []()
	{
		return std::make_unique<DummyScript>();
	});

	const std::filesystem::path path = TestDirectory() / "clearing.json";
	WriteFile(path, R"({
		"version": 1,
		"name": "clearing",
		"settings": {
			"music": "assets/audio/forest.wav",
			"background": { "r": 0.1, "g": 0.2, "b": 0.3, "a": 1 },
			"spawnPoints": [ { "name": "player", "x": 50, "y": 60 } ]
		},
		"objects": [
			{
				"name": "Grove",
				"position": { "x": 100, "y": 50 },
				"children": [
					{
						"name": "Sapling",
						"position": { "x": 10, "y": 20 },
						"components": [
							{ "type": "Sprite", "texture": "assets/sprites/tree.bmp" },
							{ "type": "BoxCollider", "width": 12, "height": 8, "offset": { "x": 1, "y": 2 } }
						]
					}
				]
			},
			{
				"name": "Hero",
				"tag": "Player",
				"active": true,
				"position": { "x": 5, "y": 5 },
				"components": [
					{ "type": "Script", "name": "DummyScript", "label": "hero" },
					{ "type": "Script", "name": "MissingScript" }
				]
			},
			{
				"type": "Camera",
				"name": "MainCamera",
				"zoom": 1.25
			},
			{
				"name": "Hidden",
				"active": false
			}
		]
	})");

	const engine::LevelLoadResult loaded = engine::LevelLoader::LoadFromFile(path.string());
	EXPECT(loaded.ok);
	EXPECT(loaded.scene != nullptr);
	if (loaded.scene == nullptr)
		return;

	EXPECT(loaded.scene->GetName() == "clearing");
	EXPECT(loaded.scene->GetVersion() == 1);
	EXPECT(loaded.scene->GetMusic() == "assets/audio/forest.wav");
	EXPECT(loaded.scene->GetBackground().r > 0.09f && loaded.scene->GetBackground().r < 0.11f);
	EXPECT(loaded.scene->FindSpawn("player") != nullptr);
	EXPECT(loaded.scene->FindSpawn("player")->position.x == 50.f);
	EXPECT(loaded.scene->FindSpawn("player")->position.y == 60.f);

	engine::GameObject* sapling = loaded.scene->FindByName("Sapling");
	EXPECT(sapling != nullptr);
	EXPECT(sapling->GetParent() != nullptr);
	EXPECT(sapling->GetParent()->name == "Grove");
	const engine::Point world = sapling->GetWorldPosition();
	EXPECT(world.x > 109.f && world.x < 111.f);
	EXPECT(world.y > 69.f && world.y < 71.f);
	engine::Sprite* sprite = sapling->GetComponent<engine::Sprite>();
	EXPECT(sprite != nullptr);
	EXPECT(sprite->texturePath == "assets/sprites/tree.bmp");
	engine::BoxCollider* collider = sapling->GetComponent<engine::BoxCollider>();
	EXPECT(collider != nullptr);
	EXPECT(collider->width == 12.f);
	EXPECT(collider->height == 8.f);
	EXPECT(collider->offset.x == 1.f);

	engine::GameObject* hero = loaded.scene->FindByTag("Player");
	EXPECT(hero != nullptr);
	EXPECT(hero->GetTransform().position.x == 50.f);
	EXPECT(hero->GetTransform().position.y == 60.f);
	DummyScript* script = hero->GetComponent<DummyScript>();
	EXPECT(script != nullptr);
	EXPECT(script->label == "hero");

	engine::Camera* camera = loaded.scene->GetMainCamera();
	EXPECT(camera != nullptr);
	EXPECT(camera->zoom > 1.24f && camera->zoom < 1.26f);
	EXPECT(camera->backgroundColor.b > 0.29f && camera->backgroundColor.b < 0.31f);

	engine::GameObject* hidden = loaded.scene->FindByName("Hidden");
	EXPECT(hidden != nullptr);
	EXPECT(hidden->active == false);
	EXPECT(hidden->IsActiveInWorld() == false);
}

void TestOlderVersionStillLoads()
{
	const std::filesystem::path path = TestDirectory() / "legacy.json";
	WriteFile(path, R"({
		"version": 0,
		"name": "legacy",
		"objects": [ { "name": "Rock", "position": { "x": 3, "y": 4 } } ]
	})");

	const engine::LevelLoadResult loaded = engine::LevelLoader::LoadFromFile(path.string());
	EXPECT(loaded.ok);
	EXPECT(loaded.scene != nullptr);
	if (loaded.scene == nullptr)
		return;
	EXPECT(loaded.scene->GetVersion() == 0);
	EXPECT(loaded.scene->GetMusic().empty());
	EXPECT(loaded.scene->FindByName("Rock") != nullptr);
	EXPECT(loaded.scene->FindByName("Rock")->GetTransform().position.x == 3.f);
}

void TestMissingFileDoesNotCrash()
{
	const std::string path = (TestDirectory() / "missing.json").string();
	std::filesystem::remove(path);
	const engine::LevelLoadResult loaded = engine::LevelLoader::LoadFromFile(path);
	EXPECT(loaded.ok == false);
	EXPECT(loaded.scene == nullptr);
	EXPECT(loaded.error.find(path) != std::string::npos);
	EXPECT(loaded.error.find("does not exist") != std::string::npos);
}

void TestBrokenFileDoesNotCrash()
{
	const std::filesystem::path path = TestDirectory() / "broken.json";
	WriteFile(path, "{ this is not json");
	const engine::LevelLoadResult loaded = engine::LevelLoader::LoadFromFile(path.string());
	EXPECT(loaded.ok == false);
	EXPECT(loaded.scene == nullptr);
	EXPECT(loaded.error.find(path.string()) != std::string::npos);
	EXPECT(loaded.error.find("not valid JSON") != std::string::npos);
}

void TestUnsupportedVersionDoesNotCrash()
{
	const std::filesystem::path path = TestDirectory() / "future.json";
	WriteFile(path, R"({ "version": 99, "objects": [] })");
	const engine::LevelLoadResult loaded = engine::LevelLoader::LoadFromFile(path.string());
	EXPECT(loaded.ok == false);
	EXPECT(loaded.error.find("unsupported version") != std::string::npos);
	EXPECT(loaded.error.find(path.string()) != std::string::npos);
}

void TestAnotherFileIsAnotherLevel()
{
	const std::filesystem::path first = TestDirectory() / "one.json";
	const std::filesystem::path second = TestDirectory() / "two.json";
	WriteFile(first, R"({ "version": 1, "name": "one", "objects": [ { "name": "OnlyOne" } ] })");
	WriteFile(second, R"({ "version": 1, "name": "two", "objects": [ { "name": "OnlyTwo" } ] })");

	const engine::LevelLoadResult loaded_first = engine::LevelLoader::LoadFromFile(first.string());
	const engine::LevelLoadResult loaded_second = engine::LevelLoader::LoadFromFile(second.string());
	EXPECT(loaded_first.ok && loaded_second.ok);
	EXPECT(loaded_first.scene->FindByName("OnlyOne") != nullptr);
	EXPECT(loaded_first.scene->FindByName("OnlyTwo") == nullptr);
	EXPECT(loaded_second.scene->FindByName("OnlyTwo") != nullptr);
}

}

int main()
{
	TestWorldTransform();
	TestLoadsLevelContents();
	TestOlderVersionStillLoads();
	TestMissingFileDoesNotCrash();
	TestBrokenFileDoesNotCrash();
	TestUnsupportedVersionDoesNotCrash();
	TestAnotherFileIsAnotherLevel();

	if (g_failed != 0)
	{
		std::cerr << g_failed << " check(s) failed\n";
		return EXIT_FAILURE;
	}
	std::cout << "level loader tests passed\n";
	return EXIT_SUCCESS;
}
