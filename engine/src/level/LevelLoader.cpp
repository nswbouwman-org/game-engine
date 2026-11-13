// Copyright (c) 2026 Team F
#include "engine/level/LevelLoader.h"

#include <exception>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <utility>

#include <nlohmann/json.hpp>

#include "engine/components/BoxCollider.h"
#include "engine/components/ScriptRegistry.h"
#include "engine/components/Sprite.h"
#include "engine/core/Logger.h"
#include "engine/world/Camera.h"

namespace engine
{
namespace
{

using json = nlohmann::json;

std::string Fail(const std::string& path, const std::string& reason)
{
	return "Level file is invalid: " + path + " (" + reason + ")";
}

Point ReadPoint(const json& node, Point fallback)
{
	Point point = fallback;
	if (!node.is_object())
		return point;
	if (node.contains("x") && node["x"].is_number())
		point.x = node["x"].get<float>();
	if (node.contains("y") && node["y"].is_number())
		point.y = node["y"].get<float>();
	return point;
}

Color ReadColor(const json& node, Color fallback)
{
	Color color = fallback;
	if (!node.is_object())
		return color;
	if (node.contains("r") && node["r"].is_number())
		color.r = node["r"].get<float>();
	if (node.contains("g") && node["g"].is_number())
		color.g = node["g"].get<float>();
	if (node.contains("b") && node["b"].is_number())
		color.b = node["b"].get<float>();
	if (node.contains("a") && node["a"].is_number())
		color.a = node["a"].get<float>();
	return color;
}

std::string PropertyString(const json& value)
{
	if (value.is_string())
		return value.get<std::string>();
	return value.dump();
}

bool ReadObject(const json& node, const std::string& path, std::string& out_error, std::unique_ptr<GameObject>& out_object);

bool ReadComponents(GameObject& object, const json& components, const std::string& path, std::string& out_error)
{
	if (!components.is_array())
	{
		out_error = Fail(path, "components must be an array on '" + object.name + "'");
		return false;
	}

	for (const json& component : components)
	{
		if (!component.is_object() || !component.contains("type") || !component["type"].is_string())
		{
			out_error = Fail(path, "a component on '" + object.name + "' is missing a type");
			return false;
		}

		const std::string type = component["type"].get<std::string>();
		if (type == "Sprite")
		{
			if (!component.contains("texture") || !component["texture"].is_string())
			{
				out_error = Fail(path, "Sprite on '" + object.name + "' is missing a texture path");
				return false;
			}
			Sprite* sprite = object.AddComponent<Sprite>();
			sprite->texturePath = component["texture"].get<std::string>();
			if (component.contains("tint"))
				sprite->tint = ReadColor(component["tint"], sprite->tint);
		}
		else if (type == "BoxCollider")
		{
			BoxCollider* collider = object.AddComponent<BoxCollider>();
			if (component.contains("width") && component["width"].is_number())
				collider->width = component["width"].get<float>();
			if (component.contains("height") && component["height"].is_number())
				collider->height = component["height"].get<float>();
			if (component.contains("offset"))
				collider->offset = ReadPoint(component["offset"], collider->offset);
		}
		else if (type == "Script")
		{
			if (!component.contains("name") || !component["name"].is_string())
			{
				out_error = Fail(path, "Script on '" + object.name + "' is missing a name");
				return false;
			}
			const std::string script_name = component["name"].get<std::string>();
			std::unique_ptr<BehaviourScript> script = ScriptRegistry::Create(script_name);
			if (script == nullptr)
			{
				Logger::LogWarning("Unknown script '" + script_name + "' on '" + object.name + "' in " + path);
				continue;
			}
			BehaviourScript* raw = script.get();
			for (const auto& entry : component.items())
			{
				if (entry.key() == "type" || entry.key() == "name")
					continue;
				raw->SetProperty(entry.key(), PropertyString(entry.value()));
			}
			object.AdoptComponent(std::move(script));
		}
		else
		{
			Logger::LogWarning("Unknown component '" + type + "' on '" + object.name + "' in " + path);
		}
	}
	return true;
}

bool ReadObject(const json& node, const std::string& path, std::string& out_error, std::unique_ptr<GameObject>& out_object)
{
	if (!node.is_object())
	{
		out_error = Fail(path, "an object entry must be a JSON object");
		return false;
	}

	const std::string type = node.contains("type") && node["type"].is_string()
		? node["type"].get<std::string>()
		: "GameObject";

	std::unique_ptr<GameObject> object;
	if (type == "Camera")
		object = std::make_unique<Camera>();
	else if (type == "GameObject")
		object = std::make_unique<GameObject>();
	else
	{
		Logger::LogWarning("Unknown object type '" + type + "' in " + path + ", creating a GameObject");
		object = std::make_unique<GameObject>();
	}

	if (node.contains("name") && node["name"].is_string())
		object->name = node["name"].get<std::string>();
	if (node.contains("tag") && node["tag"].is_string())
		object->tag = node["tag"].get<std::string>();
	if (node.contains("active") && node["active"].is_boolean())
		object->active = node["active"].get<bool>();
	if (node.contains("position"))
		object->GetTransform().position = ReadPoint(node["position"], object->GetTransform().position);
	if (node.contains("rotation") && node["rotation"].is_number())
		object->GetTransform().rotation = node["rotation"].get<float>();
	if (node.contains("scale") && node["scale"].is_number())
	{
		const float scale = node["scale"].get<float>();
		object->GetTransform().scale = Point{ scale, scale };
	}
	else if (node.contains("scale") && node["scale"].is_object())
	{
		object->GetTransform().scale = ReadPoint(node["scale"], object->GetTransform().scale);
	}

	if (Camera* camera = dynamic_cast<Camera*>(object.get()))
	{
		if (node.contains("zoom") && node["zoom"].is_number())
			camera->zoom = node["zoom"].get<float>();
	}

	if (node.contains("components") && !ReadComponents(*object, node["components"], path, out_error))
		return false;

	if (node.contains("children"))
	{
		if (!node["children"].is_array())
		{
			out_error = Fail(path, "children of '" + object->name + "' must be an array");
			return false;
		}
		for (const json& child_node : node["children"])
		{
			std::unique_ptr<GameObject> child;
			if (!ReadObject(child_node, path, out_error, child))
				return false;
			object->AddChild(std::move(child));
		}
	}

	out_object = std::move(object);
	return true;
}

void ApplyPlayerSpawn(Scene& scene)
{
	const SpawnPoint* spawn = scene.FindSpawn("player");
	if (spawn == nullptr)
		return;
	GameObject* player = scene.FindByTag("Player");
	if (player == nullptr || player->GetParent() != nullptr)
		return;
	player->GetTransform().position = spawn->position;
}

}

LevelLoadResult LevelLoader::LoadFromFile(const std::string& path)
{
	LevelLoadResult result;
	try
	{
		const std::filesystem::path file(path);
		if (!std::filesystem::exists(file))
		{
			result.error = "Level file not found: " + path + " (the file does not exist)";
			return result;
		}
		if (std::filesystem::is_directory(file))
		{
			result.error = Fail(path, "the path is a directory, not a file");
			return result;
		}

		std::ifstream stream(file);
		if (!stream)
		{
			result.error = Fail(path, "the file could not be opened");
			return result;
		}

		std::stringstream buffer;
		buffer << stream.rdbuf();
		std::string text = buffer.str();
		if (text.size() >= 3
			&& static_cast<unsigned char>(text[0]) == 0xEF
			&& static_cast<unsigned char>(text[1]) == 0xBB
			&& static_cast<unsigned char>(text[2]) == 0xBF)
		{
			text.erase(0, 3);
		}

		const json root = json::parse(text, nullptr, false);
		if (root.is_discarded())
		{
			result.error = Fail(path, "the file is not valid JSON");
			return result;
		}
		if (!root.is_object())
		{
			result.error = Fail(path, "the root must be an object");
			return result;
		}

		int version = 0;
		if (root.contains("version"))
		{
			if (!root["version"].is_number_integer())
			{
				result.error = Fail(path, "version must be an integer");
				return result;
			}
			version = root["version"].get<int>();
			if (version < 0 || version > kSupportedVersion)
			{
				result.error = Fail(path, "unsupported version " + std::to_string(version)
					+ ", supported versions are 0 through " + std::to_string(kSupportedVersion));
				return result;
			}
		}

		if (!root.contains("objects") || !root["objects"].is_array())
		{
			result.error = Fail(path, "missing objects array");
			return result;
		}

		std::string scene_name = file.stem().string();
		if (root.contains("name") && root["name"].is_string())
			scene_name = root["name"].get<std::string>();

		auto scene = std::make_unique<Scene>(scene_name);
		scene->SetVersion(version);

		if (root.contains("settings"))
		{
			if (!root["settings"].is_object())
			{
				result.error = Fail(path, "settings must be an object");
				return result;
			}
			const json& settings = root["settings"];
			if (settings.contains("background"))
				scene->SetBackground(ReadColor(settings["background"], scene->GetBackground()));
			if (settings.contains("music") && settings["music"].is_string())
				scene->SetMusic(settings["music"].get<std::string>());
			if (settings.contains("spawnPoints"))
			{
				if (!settings["spawnPoints"].is_array())
				{
					result.error = Fail(path, "spawnPoints must be an array");
					return result;
				}
				for (const json& spawn_node : settings["spawnPoints"])
				{
					if (!spawn_node.is_object() || !spawn_node.contains("name") || !spawn_node["name"].is_string())
					{
						result.error = Fail(path, "a spawn point is missing a name");
						return result;
					}
					SpawnPoint spawn;
					spawn.name = spawn_node["name"].get<std::string>();
					if (spawn_node.contains("position"))
						spawn.position = ReadPoint(spawn_node["position"], spawn.position);
					else
						spawn.position = ReadPoint(spawn_node, spawn.position);
					scene->AddSpawn(std::move(spawn));
				}
			}
		}

		if (Camera* camera = scene->GetMainCamera())
			camera->backgroundColor = scene->GetBackground();

		for (const json& object_node : root["objects"])
		{
			std::unique_ptr<GameObject> object;
			std::string error;
			if (!ReadObject(object_node, path, error, object))
			{
				result.error = error;
				return result;
			}
			scene->AddGameObject(std::move(object));
		}

		if (Camera* camera = scene->GetMainCamera())
			camera->backgroundColor = scene->GetBackground();
		ApplyPlayerSpawn(*scene);

		result.ok = true;
		result.scene = std::move(scene);
		return result;
	}
	catch (const std::exception& exception)
	{
		result.ok = false;
		result.scene.reset();
		result.error = Fail(path, exception.what());
		return result;
	}
}

}
