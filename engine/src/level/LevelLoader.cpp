#include "engine/level/LevelLoader.h"

#include "level/LevelLoadScope.h"

#include <cmath>
#include <exception>
#include <filesystem>
#include <string>
#include <utility>

#include "engine/components/BoxCollider.h"
#include "engine/components/Sprite.h"
#include "engine/core/Color.h"
#include "engine/core/Logger.h"
#include "engine/core/Point.h"
#include "engine/level/SpawnPoint.h"
#include "engine/ui/UIObject.h"
#include "engine/world/Camera.h"
#include "engine/world/GameObject.h"
#include "engine/world/Scene.h"
#include "facades/IAudioFacade.h"
#include "facades/IJsonFacade.h"
#include "facades/JsonFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		bool Report(const std::string& path, const std::string& reason, bool saving)
		{
			const char* prefix = saving ? "Level file could not be saved: " : "Level file is invalid: ";
			Logger::LogError(std::string(prefix) + path + " (" + reason + ")");
			return false;
		}

		std::string ObjectName(IJsonFacade& json, JsonNode node)
		{
			if (!json.HasKey(node, "name"))
				return {};
			const JsonNode value = json.GetKey(node, "name");
			if (!json.IsString(value))
				return {};
			return json.GetString(value);
		}

		std::string ObjectLabel(const std::string& objectName)
		{
			return objectName.empty() ? "GameObject" : objectName;
		}

		float ReadFloat(IJsonFacade& json, JsonNode object, const char* key, float fallback)
		{
			if (!json.HasKey(object, key))
				return fallback;
			const JsonNode value = json.GetKey(object, key);
			if (!json.IsNumber(value))
				return fallback;
			return static_cast<float>(json.GetNumber(value));
		}

		bool ReadBool(IJsonFacade& json, JsonNode object, const char* key, bool fallback)
		{
			if (!json.HasKey(object, key))
				return fallback;
			const JsonNode value = json.GetKey(object, key);
			if (!json.IsBool(value))
				return fallback;
			return json.GetBool(value);
		}

		Point ReadPoint(IJsonFacade& json, JsonNode node, Point fallback)
		{
			if (!json.IsObject(node))
				return fallback;

			Point point = fallback;
			point.x = ReadFloat(json, node, "x", point.x);
			point.y = ReadFloat(json, node, "y", point.y);
			return point;
		}

		Color ReadColor(IJsonFacade& json, JsonNode node, Color fallback)
		{
			if (!json.IsObject(node))
				return fallback;

			Color color = fallback;
			color.r = ReadFloat(json, node, "r", color.r);
			color.g = ReadFloat(json, node, "g", color.g);
			color.b = ReadFloat(json, node, "b", color.b);
			color.a = ReadFloat(json, node, "a", color.a);
			return color;
		}

		bool ValidateComponents(IJsonFacade& json, JsonNode components, const std::string& label, std::string& reason)
		{
			if (!json.IsArray(components))
			{
				reason = "components must be an array on '" + label + "'";
				return false;
			}

			const std::size_t count = json.GetSize(components);
			for (std::size_t index = 0; index < count; ++index)
			{
				const JsonNode component = json.GetAt(components, index);
				if (!json.IsObject(component) || !json.HasKey(component, "type") ||
					!json.IsString(json.GetKey(component, "type")))
				{
					reason = "a component on '" + label + "' is missing a type";
					return false;
				}

				const std::string type = json.GetString(json.GetKey(component, "type"));
				if (type == "Sprite")
				{
					if (!json.HasKey(component, "texture") || !json.IsString(json.GetKey(component, "texture")))
					{
						reason = "Sprite on '" + label + "' is missing a texture path";
						return false;
					}
				}
			}
			return true;
		}

		bool ValidateObject(IJsonFacade& json, JsonNode node, std::string& reason)
		{
			if (!json.IsObject(node))
			{
				reason = "an object entry must be a JSON object";
				return false;
			}

			const std::string label = ObjectLabel(ObjectName(json, node));
			if (json.HasKey(node, "components") &&
				!ValidateComponents(json, json.GetKey(node, "components"), label, reason))
				return false;

			if (!json.HasKey(node, "children"))
				return true;

			const JsonNode children = json.GetKey(node, "children");
			if (!json.IsArray(children))
			{
				reason = "children of '" + label + "' must be an array";
				return false;
			}

			const std::size_t count = json.GetSize(children);
			for (std::size_t index = 0; index < count; ++index)
			{
				if (!ValidateObject(json, json.GetAt(children, index), reason))
					return false;
			}
			return true;
		}

		bool ValidateSettings(IJsonFacade& json, JsonNode settings, std::string& reason)
		{
			if (!json.IsObject(settings))
			{
				reason = "settings must be an object";
				return false;
			}
			if (!json.HasKey(settings, "spawnPoints"))
				return true;

			const JsonNode spawns = json.GetKey(settings, "spawnPoints");
			if (!json.IsArray(spawns))
			{
				reason = "spawnPoints must be an array";
				return false;
			}

			const std::size_t count = json.GetSize(spawns);
			for (std::size_t index = 0; index < count; ++index)
			{
				const JsonNode spawn = json.GetAt(spawns, index);
				if (!json.IsObject(spawn) || !json.HasKey(spawn, "name") || !json.IsString(json.GetKey(spawn, "name")))
				{
					reason = "a spawn point is missing a name";
					return false;
				}
			}
			return true;
		}

		bool ValidateRoot(IJsonFacade& json, std::string& reason)
		{
			const JsonNode root = json.GetRoot();
			if (!json.IsObject(root))
			{
				reason = "the root must be an object";
				return false;
			}

			if (json.HasKey(root, "version"))
			{
				const JsonNode versionNode = json.GetKey(root, "version");
				if (!json.IsInteger(versionNode))
				{
					reason = "version must be an integer";
					return false;
				}

				const int version = json.GetInteger(versionNode);
				if (version < 0 || version > LevelLoader::SupportedVersion)
				{
					reason = "unsupported version " + std::to_string(version) + ", supported versions are 0 through " +
							 std::to_string(LevelLoader::SupportedVersion);
					return false;
				}
			}

			if (!json.HasKey(root, "objects") || !json.IsArray(json.GetKey(root, "objects")))
			{
				reason = "missing objects array";
				return false;
			}

			if (json.HasKey(root, "settings") && !ValidateSettings(json, json.GetKey(root, "settings"), reason))
				return false;

			const JsonNode objects = json.GetKey(root, "objects");
			const std::size_t count = json.GetSize(objects);
			for (std::size_t index = 0; index < count; ++index)
			{
				if (!ValidateObject(json, json.GetAt(objects, index), reason))
					return false;
			}
			return true;
		}

		void BuildComponents(IJsonFacade& json, JsonNode components, GameObject& object, const std::string& path)
		{
			if (!json.IsArray(components))
				return;

			const std::size_t count = json.GetSize(components);
			for (std::size_t index = 0; index < count; ++index)
			{
				const JsonNode component = json.GetAt(components, index);
				if (!json.IsObject(component) || !json.HasKey(component, "type") ||
					!json.IsString(json.GetKey(component, "type")))
					continue;

				const std::string type = json.GetString(json.GetKey(component, "type"));
				if (type == "Sprite")
				{
					Sprite* sprite = object.AddComponent<Sprite>();
					const JsonNode texture = json.GetKey(component, "texture");
					if (json.IsString(texture))
						sprite->texturePath = json.GetString(texture);
					if (json.HasKey(component, "tint"))
						sprite->tint = ReadColor(json, json.GetKey(component, "tint"), sprite->tint);
				}
				else if (type == "BoxCollider")
				{
					BoxCollider* collider = object.AddComponent<BoxCollider>();
					collider->width = ReadFloat(json, component, "width", collider->width);
					collider->height = ReadFloat(json, component, "height", collider->height);
					if (json.HasKey(component, "offset"))
						collider->offset = ReadPoint(json, json.GetKey(component, "offset"), collider->offset);
				}
				else
				{
					Logger::LogWarning("Unknown component '" + type + "' on '" + object.name + "' in " + path);
				}
			}
		}

		GameObject* BuildObject(IJsonFacade& json, JsonNode node, Scene& scene, const std::string& path)
		{
			std::string type = "GameObject";
			if (json.HasKey(node, "type") && json.IsString(json.GetKey(node, "type")))
				type = json.GetString(json.GetKey(node, "type"));

			const bool isCamera = type == "Camera";
			if (!isCamera && type != "GameObject")
				Logger::LogWarning("Unknown object type '" + type + "' in " + path + ", creating a GameObject");

			const std::string objectName = ObjectName(json, node);
			GameObject* object = nullptr;
			Camera* camera = nullptr;
			if (isCamera)
			{
				camera = scene.CreateGameObject<Camera>(objectName);
				object = camera;
				if (scene.GetMainCamera() == nullptr)
					scene.SetMainCamera(camera);
			}
			else
			{
				object = scene.CreateGameObject(objectName);
			}

			if (json.HasKey(node, "tag") && json.IsString(json.GetKey(node, "tag")))
				object->tag = json.GetString(json.GetKey(node, "tag"));
			object->active = ReadBool(json, node, "active", object->active);

			if (json.HasKey(node, "position"))
			{
				object->GetTransform().position =
					ReadPoint(json, json.GetKey(node, "position"), object->GetTransform().position);
			}
			object->GetTransform().rotation = ReadFloat(json, node, "rotation", object->GetTransform().rotation);

			if (json.HasKey(node, "scale"))
			{
				const JsonNode scale = json.GetKey(node, "scale");
				if (json.IsNumber(scale))
				{
					const float uniform = static_cast<float>(json.GetNumber(scale));
					object->GetTransform().scale = Point{ uniform, uniform };
				}
				else if (json.IsObject(scale))
				{
					object->GetTransform().scale = ReadPoint(json, scale, object->GetTransform().scale);
				}
			}

			if (camera != nullptr)
				camera->zoom = ReadFloat(json, node, "zoom", camera->zoom);

			if (json.HasKey(node, "components"))
				BuildComponents(json, json.GetKey(node, "components"), *object, path);

			if (json.HasKey(node, "children") && json.IsArray(json.GetKey(node, "children")))
			{
				const JsonNode children = json.GetKey(node, "children");
				const std::size_t count = json.GetSize(children);
				for (std::size_t index = 0; index < count; ++index)
				{
					GameObject* child = BuildObject(json, json.GetAt(children, index), scene, path);
					if (child != nullptr)
						child->SetParent(object);
				}
			}
			return object;
		}

		void ApplySettings(IJsonFacade& json, Scene& scene, const std::string& path)
		{
			const JsonNode root = json.GetRoot();
			scene.SetLevelVersion(0);
			if (json.HasKey(root, "version") && json.IsInteger(json.GetKey(root, "version")))
				scene.SetLevelVersion(json.GetInteger(json.GetKey(root, "version")));

			if (json.HasKey(root, "name") && json.IsString(json.GetKey(root, "name")))
				scene.SetLevelName(json.GetString(json.GetKey(root, "name")));
			else
				scene.SetLevelName(std::filesystem::path(path).stem().string());

			scene.SetMusic("");
			scene.SetBackground(Color{ 0.20f, 0.36f, 0.22f, 1.0f });
			scene.ClearSpawnPoints();

			if (!json.HasKey(root, "settings") || !json.IsObject(json.GetKey(root, "settings")))
				return;

			const JsonNode settings = json.GetKey(root, "settings");
			if (json.HasKey(settings, "background"))
				scene.SetBackground(ReadColor(json, json.GetKey(settings, "background"), scene.GetBackground()));
			if (json.HasKey(settings, "music") && json.IsString(json.GetKey(settings, "music")))
				scene.SetMusic(json.GetString(json.GetKey(settings, "music")));

			if (!json.HasKey(settings, "spawnPoints") || !json.IsArray(json.GetKey(settings, "spawnPoints")))
				return;

			const JsonNode spawns = json.GetKey(settings, "spawnPoints");
			const std::size_t count = json.GetSize(spawns);
			for (std::size_t index = 0; index < count; ++index)
			{
				const JsonNode spawnNode = json.GetAt(spawns, index);
				SpawnPoint spawn;
				spawn.name = json.GetString(json.GetKey(spawnNode, "name"));
				if (json.HasKey(spawnNode, "position"))
					spawn.position = ReadPoint(json, json.GetKey(spawnNode, "position"), spawn.position);
				else
					spawn.position = ReadPoint(json, spawnNode, spawn.position);
				scene.AddSpawnPoint(std::move(spawn));
			}
		}

		void ApplyPlayerSpawn(Scene& scene)
		{
			const SpawnPoint* spawn = scene.FindSpawnPoint("player");
			if (spawn == nullptr)
				return;

			GameObject* player = scene.FindByTag("Player");
			if (player == nullptr || player->GetParent() != nullptr)
				return;
			player->GetTransform().position = spawn->position;
		}

		void PlayLevelMusic(const Scene& scene)
		{
			// A background load (US02) must not touch SFML audio. SceneManager plays the track afterwards.
			if (g_deferLevelMusic)
				return;

			IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>();
			if (audio == nullptr)
				return;

			if (scene.GetMusic().empty())
				audio->StopMusic();
			else
				audio->PlayMusic(scene.GetMusic(), scene.GetMusicVolume());
		}

		bool NearlyEqual(float left, float right)
		{
			return std::fabs(left - right) <= 0.0001f;
		}

		JsonNode WritePoint(IJsonFacade& json, Point point)
		{
			const JsonNode node = json.CreateObject();
			json.SetKey(node, "x", json.CreateNumber(point.x));
			json.SetKey(node, "y", json.CreateNumber(point.y));
			return node;
		}

		JsonNode WriteColor(IJsonFacade& json, const Color& color)
		{
			const JsonNode node = json.CreateObject();
			json.SetKey(node, "r", json.CreateNumber(color.r));
			json.SetKey(node, "g", json.CreateNumber(color.g));
			json.SetKey(node, "b", json.CreateNumber(color.b));
			json.SetKey(node, "a", json.CreateNumber(color.a));
			return node;
		}

		JsonNode WriteObject(IJsonFacade& json, const GameObject& object)
		{
			const JsonNode node = json.CreateObject();
			const Camera* camera = dynamic_cast<const Camera*>(&object);
			json.SetKey(node, "type", json.CreateString(camera != nullptr ? "Camera" : "GameObject"));
			json.SetKey(node, "name", json.CreateString(object.name));
			if (!object.tag.empty())
				json.SetKey(node, "tag", json.CreateString(object.tag));
			if (!object.active)
				json.SetKey(node, "active", json.CreateBool(false));

			json.SetKey(node, "position", WritePoint(json, object.GetTransform().position));
			if (!NearlyEqual(object.GetTransform().rotation, 0.0f))
				json.SetKey(node, "rotation", json.CreateNumber(object.GetTransform().rotation));

			const Point scale = object.GetTransform().scale;
			if (!NearlyEqual(scale.x, 1.0f) || !NearlyEqual(scale.y, 1.0f))
				json.SetKey(node, "scale", WritePoint(json, scale));

			if (camera != nullptr && !NearlyEqual(camera->zoom, 1.0f))
				json.SetKey(node, "zoom", json.CreateNumber(camera->zoom));

			const JsonNode components = json.CreateArray();
			bool hasComponents = false;
			if (const Sprite* sprite = object.GetComponent<Sprite>())
			{
				const JsonNode spriteNode = json.CreateObject();
				json.SetKey(spriteNode, "type", json.CreateString("Sprite"));
				json.SetKey(spriteNode, "texture", json.CreateString(sprite->texturePath));
				const Color& tint = sprite->tint;
				if (!NearlyEqual(tint.r, 1.0f) || !NearlyEqual(tint.g, 1.0f) || !NearlyEqual(tint.b, 1.0f) ||
					!NearlyEqual(tint.a, 1.0f))
				{
					json.SetKey(spriteNode, "tint", WriteColor(json, tint));
				}
				json.Push(components, spriteNode);
				hasComponents = true;
			}

			if (const BoxCollider* collider = object.GetComponent<BoxCollider>())
			{
				const JsonNode colliderNode = json.CreateObject();
				json.SetKey(colliderNode, "type", json.CreateString("BoxCollider"));
				json.SetKey(colliderNode, "width", json.CreateNumber(collider->width));
				json.SetKey(colliderNode, "height", json.CreateNumber(collider->height));
				if (!NearlyEqual(collider->offset.x, 0.0f) || !NearlyEqual(collider->offset.y, 0.0f))
					json.SetKey(colliderNode, "offset", WritePoint(json, collider->offset));
				json.Push(components, colliderNode);
				hasComponents = true;
			}

			if (hasComponents)
				json.SetKey(node, "components", components);

			const JsonNode children = json.CreateArray();
			bool hasChildren = false;
			for (GameObject* child : object.GetChildren())
			{
				if (child == nullptr || dynamic_cast<const UIObject*>(child) != nullptr)
					continue;
				if (child->persistent)
					continue;
				if (child->name.rfind("EditorUI_", 0) == 0)
					continue;
				json.Push(children, WriteObject(json, *child));
				hasChildren = true;
			}
			if (hasChildren)
				json.SetKey(node, "children", children);

			return node;
		}

		bool ShouldSkipSave(const GameObject& object)
		{
			if (object.GetParent() != nullptr)
				return true;
			if (dynamic_cast<const UIObject*>(&object) != nullptr)
				return true;
			if (object.persistent)
				return true;
			if (object.name.rfind("EditorUI_", 0) == 0)
				return true;
			if (object.name == "LevelControls" || object.name == "LevelTitle" || object.name == "LevelHelp")
				return true;
			return false;
		}

		bool ApplyLoadedDocument(JsonFacade& json, Scene& scene, const std::string& sourceLabel)
		{
			std::string reason;
			if (!ValidateRoot(json, reason))
				return Report(sourceLabel, reason, false);

			ApplySettings(json, scene, sourceLabel);

			const JsonNode objects = json.GetKey(json.GetRoot(), "objects");
			const std::size_t count = json.GetSize(objects);
			for (std::size_t index = 0; index < count; ++index)
				BuildObject(json, json.GetAt(objects, index), scene, sourceLabel);

			if (Camera* camera = scene.GetMainCamera())
				camera->backgroundColor = scene.GetBackground();

			ApplyPlayerSpawn(scene);
			PlayLevelMusic(scene);
			Logger::Log("Loaded level '" + scene.GetLevelName() + "' from " + sourceLabel);
			return true;
		}

		void BuildDocument(JsonFacade& json, const Scene& scene)
		{
			const JsonNode root = json.CreateObject();
			json.SetKey(root, "version", json.CreateInteger(scene.GetLevelVersion() > 0 ? scene.GetLevelVersion() : 1));

			const std::string levelName = scene.GetLevelName().empty() ? scene.GetName() : scene.GetLevelName();
			json.SetKey(root, "name", json.CreateString(levelName));

			const JsonNode settings = json.CreateObject();
			json.SetKey(settings, "music", json.CreateString(scene.GetMusic()));
			json.SetKey(settings, "background", WriteColor(json, scene.GetBackground()));

			const JsonNode spawns = json.CreateArray();
			for (const SpawnPoint& spawn : scene.GetSpawnPoints())
			{
				const JsonNode spawnNode = json.CreateObject();
				json.SetKey(spawnNode, "name", json.CreateString(spawn.name));
				json.SetKey(spawnNode, "x", json.CreateNumber(spawn.position.x));
				json.SetKey(spawnNode, "y", json.CreateNumber(spawn.position.y));
				json.Push(spawns, spawnNode);
			}
			json.SetKey(settings, "spawnPoints", spawns);
			json.SetKey(root, "settings", settings);

			const JsonNode objects = json.CreateArray();
			scene.ForEachGameObject(
				[&json, &objects](const GameObject& object)
				{
					if (ShouldSkipSave(object))
						return;
					json.Push(objects, WriteObject(json, object));
				});
			json.SetKey(root, "objects", objects);
			json.SetRoot(root);
		}

	} // namespace

	bool LevelLoader::Load(Scene& scene, const std::string& path)
	{
		try
		{
			const std::filesystem::path file(path);
			if (!std::filesystem::exists(file))
			{
				Logger::LogError("Level file not found: " + path + " (the file does not exist)");
				return false;
			}
			if (std::filesystem::is_directory(file))
				return Report(path, "the path is a directory, not a file", false);

			JsonFacade json;
			if (!json.ReadFile(path))
			{
				std::string error = json.GetLastError();
				if (error.empty())
					error = "the file could not be opened";
				return Report(path, error, false);
			}

			scene.SetLevelPath(path);
			return ApplyLoadedDocument(json, scene, path);
		}
		catch (const std::exception& exception)
		{
			return Report(path, exception.what(), false);
		}
	}

	bool LevelLoader::LoadFromString(Scene& scene, const std::string& jsonText)
	{
		try
		{
			JsonFacade json;
			if (!json.ParseString(jsonText))
				return Report("<memory>", json.GetLastError().empty() ? "invalid JSON" : json.GetLastError(), false);
			return ApplyLoadedDocument(json, scene, "<memory>");
		}
		catch (const std::exception& exception)
		{
			return Report("<memory>", exception.what(), false);
		}
	}

	std::string LevelLoader::SaveToString(const Scene& scene)
	{
		JsonFacade json;
		BuildDocument(json, scene);
		return json.DumpString(2);
	}

	bool LevelLoader::Save(const Scene& scene, const std::string& path)
	{
		try
		{
			if (path.empty())
				return Report(path, "the path is empty", true);

			const std::filesystem::path file(path);
			if (std::filesystem::exists(file) && std::filesystem::is_directory(file))
				return Report(path, "the path is a directory, not a file", true);

			JsonFacade json;
			BuildDocument(json, scene);

			if (!json.WriteFile(path))
			{
				std::string error = json.GetLastError();
				if (error.empty())
					error = "the file could not be written";
				return Report(path, error, true);
			}

			const std::string levelName = scene.GetLevelName().empty() ? scene.GetName() : scene.GetLevelName();
			Logger::Log("Saved level '" + levelName + "' to " + path);
			return true;
		}
		catch (const std::exception& exception)
		{
			return Report(path, exception.what(), true);
		}
	}

} // namespace engine
