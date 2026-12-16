#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include <engine/ai/AIStateMachine.h>
#include <engine/ai/Navigation.h>
#include <engine/ai/NavigationAgent.h>
#include <engine/components/BoxCollider.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>

#include "facades/INavigationFacade.h"
#include "mocks/MockNavigationFacade.h"
#include "mocks/SceneTestAccess.h"
#include "mocks/ServiceLocatorGuard.h"

using engine::SceneTestAccess;

namespace
{

	// A wall of one cell wide at x = 160..192, from the top down to y = 288. Cells of 32 pixels,
	// so the wall blocks column 5 in rows 0..8. Row 9 stays open: the only way around.
	void AddWall(engine::Scene& scene, float height = 288.0f)
	{
		auto* wall = scene.CreateGameObject("Wall");
		wall->GetTransform().position = { 176.0f, height * 0.5f };
		auto* collider = wall->AddComponent<engine::BoxCollider>();
		collider->width = 30.0f;
		collider->height = height - 2.0f;
	}

	std::filesystem::path WriteGuardJson()
	{
		const std::filesystem::path path = std::filesystem::temp_directory_path() / "game_engine_ai_test.json";
		std::ofstream file(path);
		REQUIRE(file.is_open());
		file << R"({
  "detectionRange": 200,
  "loseRange": 300,
  "start": "Wander",
  "states": {
    "Wander": { "behaviour": "wander", "speed": 50 },
    "Chase":  { "behaviour": "chase",  "speed": 100 },
    "Return": { "behaviour": "return", "speed": 80 }
  },
  "transitions": [
    { "from": "Wander", "to": "Chase",  "if": "seesPlayer" },
    { "from": "Chase",  "to": "Return", "if": "playerFar" },
    { "from": "Return", "to": "Chase",  "if": "seesPlayer" },
    { "from": "Return", "to": "Wander", "if": "atHome" }
  ]
})";
		return path;
	}

} // namespace

TEST_CASE("a route goes around obstacles on the grid", "[US13][Minimum]")
{
	test::MockNavigationFacade navigation;
	test::ServiceLocatorGuard<engine::INavigationFacade> guard(&navigation);

	engine::Scene scene;
	AddWall(scene);
	engine::Navigation::BuildGrid(scene, { 0.0f, 0.0f }, { 320.0f, 320.0f }, 32.0f);

	const std::vector<engine::Point> path = engine::Navigation::FindPath({ 48.0f, 48.0f }, { 272.0f, 48.0f });

	REQUIRE_FALSE(path.empty());
	bool usesTheGap = false;
	for (engine::Point point : path)
	{
		REQUIRE(engine::Navigation::IsWalkable(point));
		usesTheGap = usesTheGap || point.y > 288.0f;
	}
	REQUIRE(usesTheGap);
}

TEST_CASE("an unreachable goal gives an empty route and the NPC stays put", "[US13][Minimum]")
{
	test::MockNavigationFacade navigation;
	test::ServiceLocatorGuard<engine::INavigationFacade> guard(&navigation);

	engine::Scene scene;
	AddWall(scene, 320.0f); // closes the gap too
	auto* npc = scene.CreateGameObject("Npc");
	npc->GetTransform().position = { 48.0f, 48.0f };
	auto* agent = npc->AddComponent<engine::NavigationAgent>();
	engine::Navigation::BuildGrid(scene, { 0.0f, 0.0f }, { 320.0f, 320.0f }, 32.0f);

	agent->SetDestination({ 272.0f, 48.0f });
	SceneTestAccess::Update(scene, 0.5f);

	REQUIRE_FALSE(agent->HasPath());
	REQUIRE(npc->GetTransform().position.x == 48.0f);
}

TEST_CASE("a new route is only calculated when the goal moves to another cell", "[US13][Minimum]")
{
	test::MockNavigationFacade navigation;
	test::ServiceLocatorGuard<engine::INavigationFacade> guard(&navigation);

	engine::Scene scene;
	auto* npc = scene.CreateGameObject("Npc");
	npc->GetTransform().position = { 48.0f, 48.0f };
	auto* agent = npc->AddComponent<engine::NavigationAgent>();
	engine::Navigation::BuildGrid(scene, { 0.0f, 0.0f }, { 320.0f, 320.0f }, 32.0f);

	agent->SetDestination({ 240.0f, 240.0f });
	agent->SetDestination({ 245.0f, 250.0f }); // same cell
	REQUIRE(navigation.pathRequests == 1);

	agent->SetDestination({ 280.0f, 240.0f }); // next cell
	REQUIRE(navigation.pathRequests == 2);
}

TEST_CASE("an NPC walks along its route", "[US13][Minimum]")
{
	test::MockNavigationFacade navigation;
	test::ServiceLocatorGuard<engine::INavigationFacade> guard(&navigation);

	engine::Scene scene;
	auto* npc = scene.CreateGameObject("Npc");
	npc->GetTransform().position = { 48.0f, 48.0f };
	auto* agent = npc->AddComponent<engine::NavigationAgent>();
	agent->speed = 100.0f;
	engine::Navigation::BuildGrid(scene, { 0.0f, 0.0f }, { 320.0f, 320.0f }, 32.0f);

	agent->SetDestination({ 48.0f, 272.0f });
	for (int frame = 0; frame < 10; ++frame)
		SceneTestAccess::Update(scene, 0.1f);

	REQUIRE(npc->GetTransform().position.y > 140.0f);
}

TEST_CASE("the state machine wanders, chases and returns based on the distance to the player", "[US13][Minimum]")
{
	test::MockNavigationFacade navigation;
	test::ServiceLocatorGuard<engine::INavigationFacade> guard(&navigation);

	engine::Scene scene;
	auto* player = scene.CreateGameObject("Player");
	player->tag = "Player";
	player->GetTransform().position = { 600.0f, 600.0f };

	auto* npc = scene.CreateGameObject("Guard");
	npc->GetTransform().position = { 100.0f, 100.0f };
	npc->AddComponent<engine::NavigationAgent>();
	auto* brain = npc->AddComponent<engine::AIStateMachine>();
	REQUIRE(brain->Load(WriteGuardJson().string()));
	engine::Navigation::BuildGrid(scene, { 0.0f, 0.0f }, { 640.0f, 640.0f }, 32.0f);

	SceneTestAccess::Update(scene);
	REQUIRE(brain->GetCurrentState() == "Wander");

	player->GetTransform().position = { npc->GetTransform().position.x + 100.0f, npc->GetTransform().position.y };
	SceneTestAccess::Update(scene);
	REQUIRE(brain->GetCurrentState() == "Chase");

	player->GetTransform().position = { 600.0f, 600.0f }; // more than 300 pixels away
	SceneTestAccess::Update(scene);
	REQUIRE(brain->GetCurrentState() == "Return");

	npc->GetTransform().position = { 100.0f, 100.0f }; // back home
	SceneTestAccess::Update(scene);
	REQUIRE(brain->GetCurrentState() == "Wander");
}

TEST_CASE("an NPC does not see the player behind a wall", "[US13][Medium]")
{
	test::MockNavigationFacade navigation;
	test::ServiceLocatorGuard<engine::INavigationFacade> guard(&navigation);

	engine::Scene scene;
	AddWall(scene);
	auto* player = scene.CreateGameObject("Player");
	player->tag = "Player";
	player->GetTransform().position = { 240.0f, 48.0f }; // 192 pixels away: within range, but behind the wall

	auto* npc = scene.CreateGameObject("Guard");
	npc->GetTransform().position = { 48.0f, 48.0f };
	npc->AddComponent<engine::NavigationAgent>();
	auto* brain = npc->AddComponent<engine::AIStateMachine>();
	REQUIRE(brain->Load(WriteGuardJson().string()));
	engine::Navigation::BuildGrid(scene, { 0.0f, 0.0f }, { 320.0f, 320.0f }, 32.0f);

	SceneTestAccess::Update(scene);
	SceneTestAccess::Update(scene);

	REQUIRE_FALSE(brain->CanSeePlayer());
	REQUIRE(brain->GetCurrentState() == "Wander");
}

TEST_CASE("a missing AI file gives an error, not a crash", "[US13][Minimum]")
{
	engine::GameObject npc;
	auto* brain = npc.AddComponent<engine::AIStateMachine>();

	REQUIRE_FALSE(brain->Load("assets/ai/does_not_exist.json"));
}
