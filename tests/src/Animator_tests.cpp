#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include <engine/components/Animator.h>
#include <engine/components/Sprite.h>
#include <engine/core/IntRect.h>
#include <engine/events/AnimationEvent.h>
#include <engine/events/IEventListener.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>

#include "mocks/SceneTestAccess.h"
#include "mocks/ServiceLocatorGuard.h"
#include "services/EventQueue.h"

using engine::SceneTestAccess;

namespace
{

	class TestScene : public engine::Scene
	{
	};

	class RecordingAnimationListener : public engine::IEventListener
	{
		public:
			void OnEvent(const engine::Event& event) override
			{
				if (event.GetType() != engine::EventType::AnimationFrame)
					return;

				const auto& animationEvent = static_cast<const engine::AnimationEvent&>(event);
				names.push_back(animationEvent.name);
				frames.push_back(animationEvent.frame);
			}

			std::vector<std::string> names;
			std::vector<int> frames;
	};

	std::filesystem::path WriteTempJson(const std::string& contents)
	{
		const std::filesystem::path path =
			std::filesystem::temp_directory_path() / "game_engine_animator_test.json";
		std::ofstream file(path);
		REQUIRE(file.is_open());
		file << contents;
		return path;
	}

	const char* kIdleWalkJson = R"({
  "sheet": {
    "texture": "assets/sprites/test.png",
    "frameWidth": 32,
    "frameHeight": 32,
    "columns": 8,
    "row": 0
  },
  "animations": {
    "Idle": { "startFrame": 0, "frameCount": 1, "fps": 1, "loop": true },
    "Walk": {
      "startFrame": 1,
      "frameCount": 3,
      "fps": 10,
      "loop": true,
      "events": [ { "frame": 1, "name": "Footstep" } ]
    },
    "Attack": {
      "startFrame": 4,
      "frameCount": 2,
      "fps": 10,
      "loop": false,
      "events": [ { "frame": 1, "name": "Hit" } ]
    }
  },
  "default": "Idle",
  "transitions": [
    { "from": "Idle", "to": "Attack", "if": "attack" },
    { "from": "Walk", "to": "Attack", "if": "attack" },
    { "from": "Idle", "to": "Walk", "if": "moving" },
    { "from": "Walk", "to": "Idle", "if": "!moving" },
    { "from": "Attack", "to": "Idle", "onComplete": true, "clear": "attack" }
  ]
})";

} // namespace

TEST_CASE("IntRect IsEmpty treats non-positive size as empty", "[US09]")
{
	REQUIRE(engine::IntRect{}.IsEmpty());
	REQUIRE(engine::IntRect{ 0, 0, 0, 32 }.IsEmpty());
	REQUIRE(engine::IntRect{ 0, 0, 32, 0 }.IsEmpty());
	REQUIRE_FALSE(engine::IntRect{ 0, 0, 32, 32 }.IsEmpty());
}

TEST_CASE("Animator Load fails when the file is missing", "[US09]")
{
	TestScene scene;
	engine::GameObject* object = scene.CreateGameObject("Animated");
	object->AddComponent<engine::Sprite>();
	engine::Animator* animator = object->AddComponent<engine::Animator>();

	REQUIRE_FALSE(animator->Load("assets/animations/does_not_exist.json"));
}

TEST_CASE("Animator Load starts the default clip and sets Sprite sourceRect", "[US09]")
{
	const std::filesystem::path path = WriteTempJson(kIdleWalkJson);

	TestScene scene;
	engine::GameObject* object = scene.CreateGameObject("Animated");
	engine::Sprite* sprite = object->AddComponent<engine::Sprite>();
	engine::Animator* animator = object->AddComponent<engine::Animator>();

	REQUIRE(animator->Load(path.string()));
	SceneTestAccess::Update(scene, 0.0f);

	REQUIRE(sprite->texturePath == "assets/sprites/test.png");
	REQUIRE(sprite->sourceRect.x == 0);
	REQUIRE(sprite->sourceRect.y == 0);
	REQUIRE(sprite->sourceRect.width == 32);
	REQUIRE(sprite->sourceRect.height == 32);
}

TEST_CASE("Animator advances Walk frames and loops", "[US09]")
{
	const std::filesystem::path path = WriteTempJson(kIdleWalkJson);

	TestScene scene;
	engine::GameObject* object = scene.CreateGameObject("Animated");
	engine::Sprite* sprite = object->AddComponent<engine::Sprite>();
	engine::Animator* animator = object->AddComponent<engine::Animator>();
	REQUIRE(animator->Load(path.string()));

	animator->SetBool("moving", true);
	SceneTestAccess::Update(scene, 0.0f); // OnStart + Idle -> Walk (frame 0 = col 1)
	REQUIRE(sprite->sourceRect.x == 32);

	SceneTestAccess::Update(scene, 0.1f); // frame 1 = col 2
	REQUIRE(sprite->sourceRect.x == 64);

	SceneTestAccess::Update(scene, 0.1f); // frame 2 = col 3
	REQUIRE(sprite->sourceRect.x == 96);

	SceneTestAccess::Update(scene, 0.1f); // loop to frame 0 = col 1
	REQUIRE(sprite->sourceRect.x == 32);
}

TEST_CASE("Animator switches Idle and Walk based on the moving flag", "[US09]")
{
	const std::filesystem::path path = WriteTempJson(kIdleWalkJson);

	TestScene scene;
	engine::GameObject* object = scene.CreateGameObject("Animated");
	engine::Sprite* sprite = object->AddComponent<engine::Sprite>();
	engine::Animator* animator = object->AddComponent<engine::Animator>();
	REQUIRE(animator->Load(path.string()));
	SceneTestAccess::Update(scene, 0.0f);
	REQUIRE(sprite->sourceRect.x == 0); // Idle

	animator->SetBool("moving", true);
	SceneTestAccess::Update(scene, 0.0f);
	REQUIRE(sprite->sourceRect.x == 32); // Walk frame 0

	animator->SetBool("moving", false);
	SceneTestAccess::Update(scene, 0.0f);
	REQUIRE(sprite->sourceRect.x == 0); // Idle again
}

TEST_CASE("Animator Attack plays once then returns to Idle and clears attack", "[US09]")
{
	const std::filesystem::path path = WriteTempJson(kIdleWalkJson);

	TestScene scene;
	engine::GameObject* object = scene.CreateGameObject("Animated");
	engine::Sprite* sprite = object->AddComponent<engine::Sprite>();
	engine::Animator* animator = object->AddComponent<engine::Animator>();
	REQUIRE(animator->Load(path.string()));
	SceneTestAccess::Update(scene, 0.0f);

	animator->SetBool("attack", true);
	SceneTestAccess::Update(scene, 0.0f); // Idle -> Attack, frame 0 = col 4
	REQUIRE(sprite->sourceRect.x == 128);

	// 0.2s at 10 fps: advance to last frame, complete, then onComplete -> Idle (+ clear)
	SceneTestAccess::Update(scene, 0.2f);
	REQUIRE(sprite->sourceRect.x == 0);

	// attack was cleared: staying Idle even if we update again without setting the flag
	SceneTestAccess::Update(scene, 0.0f);
	REQUIRE(sprite->sourceRect.x == 0);
}

TEST_CASE("Animator pushes AnimationEvents for named frames", "[US09]")
{
	const std::filesystem::path path = WriteTempJson(kIdleWalkJson);

	engine::EventQueue eventQueue;
	test::ServiceLocatorGuard<engine::EventQueue> queueGuard(&eventQueue);
	RecordingAnimationListener listener;
	eventQueue.Subscribe(engine::EventType::AnimationFrame, &listener);

	TestScene scene;
	engine::GameObject* object = scene.CreateGameObject("Animated");
	object->AddComponent<engine::Sprite>();
	engine::Animator* animator = object->AddComponent<engine::Animator>();
	REQUIRE(animator->Load(path.string()));

	animator->SetBool("moving", true);
	SceneTestAccess::Update(scene, 0.0f); // enter Walk frame 0 — no Footstep yet
	eventQueue.Dispatch();
	REQUIRE(listener.names.empty());

	SceneTestAccess::Update(scene, 0.1f); // Walk frame 1 — Footstep
	eventQueue.Dispatch();
	REQUIRE(listener.names.size() == 1);
	REQUIRE(listener.names[0] == "Footstep");
	REQUIRE(listener.frames[0] == 1);

	eventQueue.Unsubscribe(engine::EventType::AnimationFrame, &listener);
}
