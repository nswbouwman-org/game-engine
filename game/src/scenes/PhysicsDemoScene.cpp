#include "scenes/PhysicsDemoScene.h"

#include <engine/components/BoxCollider.h>
#include <engine/components/CircleCollider.h>
#include <engine/components/Rigidbody.h>
#include <engine/core/DebugDraw.h>
#include <engine/input/KeyCode.h>
#include <engine/physics/Physics.h>
#include <engine/ui/Text.h>
#include <engine/world/Camera.h>

#include "scripts/PhysicsDemoController.h"
#include "scripts/SceneSwitcher.h"

namespace
{

	constexpr float ScreenWidth = 1280.0f;
	constexpr float ScreenHeight = 720.0f;
	constexpr float FloorTop = 680.0f;

	engine::GameObject* AddStaticBox(
		engine::Scene& scene, const char* name, engine::Point center, float width, float height)
	{
		engine::GameObject* wall = scene.CreateGameObject(name);
		wall->GetTransform().position = center;
		auto* collider = wall->AddComponent<engine::BoxCollider>();
		collider->width = width;
		collider->height = height;
		collider->restitution = 0.6f; // so the ball bounces
		return wall;
	}

} // namespace

void PhysicsDemoScene::OnLoad()
{
	// A side-view field: gravity pulls down, 900 pixels per second squared.
	engine::Physics::SetGravity({ 0.0f, 900.0f });
	engine::DebugDraw::SetEnabled(true); // the colliders are the picture; F2 switches them off

	auto* camera = CreateGameObject<engine::Camera>("Camera");
	camera->GetTransform().position = { ScreenWidth * 0.5f, ScreenHeight * 0.5f };
	camera->backgroundColor = { 0.10f, 0.14f, 0.18f, 1.0f };
	SetMainCamera(camera);

	// Floor and walls.
	AddStaticBox(*this, "Floor", { ScreenWidth * 0.5f, FloorTop + 20.0f }, ScreenWidth + 200.0f, 40.0f);
	AddStaticBox(*this, "WallLeft", { -20.0f, ScreenHeight * 0.5f }, 40.0f, ScreenHeight * 2.0f);
	AddStaticBox(*this, "WallRight", { ScreenWidth + 20.0f, ScreenHeight * 0.5f }, 40.0f, ScreenHeight * 2.0f);

	// A stack of 10 crates (US14 Minimum). It must stay standing.
	for (int index = 0; index < 10; ++index)
	{
		engine::GameObject* crate = CreateGameObject("Crate");
		crate->GetTransform().position = { 420.0f, FloorTop - 16.0f - 32.0f * static_cast<float>(index) };
		auto* collider = crate->AddComponent<engine::BoxCollider>();
		collider->width = 32.0f;
		collider->height = 32.0f;
		crate->AddComponent<engine::Rigidbody>()->mass = 1.0f;
	}

	// A wall to hide behind: the ray of the player stops here.
	AddStaticBox(*this, "Pillar", { 640.0f, FloorTop - 60.0f }, 24.0f, 120.0f);

	// A kinematic platform that moves by itself and pushes crates and balls (US14 Medium).
	engine::GameObject* platform = CreateGameObject("Platform");
	platform->GetTransform().position = { 800.0f, 560.0f };
	auto* platformCollider = platform->AddComponent<engine::BoxCollider>();
	platformCollider->width = 160.0f;
	platformCollider->height = 16.0f;
	platform->AddComponent<engine::Rigidbody>()->bodyType = engine::BodyType::Kinematic;

	// A trigger zone: it detects but does not block (US14 Medium).
	engine::GameObject* zone = CreateGameObject("Zone");
	zone->GetTransform().position = { 1120.0f, FloorTop - 30.0f };
	auto* zoneCollider = zone->AddComponent<engine::BoxCollider>();
	zoneCollider->width = 120.0f;
	zoneCollider->height = 60.0f;
	zoneCollider->isTrigger = true;

	// The player: a box that does not spin when it bumps into something. It has the controller.
	engine::GameObject* player = CreateGameObject("PhysicsPlayer");
	player->GetTransform().position = { 120.0f, FloorTop - 20.0f };
	auto* playerCollider = player->AddComponent<engine::BoxCollider>();
	playerCollider->width = 40.0f;
	playerCollider->height = 40.0f;
	playerCollider->friction = 0.0f; // does not stick to walls
	auto* playerBody = player->AddComponent<engine::Rigidbody>();
	playerBody->mass = 2.0f;
	playerBody->freezeRotation = true;
	player->AddComponent<PhysicsDemoController>();

	auto* help = CreateGameObject<engine::Text>("PhysicsHelp");
	help->text = "PHYSICS TEST   Left/Right: walk   Space: jump   B: ball   F2: colliders   Esc: menu";
	help->size = 18;
	help->anchor = engine::UIAnchor::TopLeft;
	help->GetTransform().position = { 12.0f, 10.0f };

	CreateGameObject("PhysicsDemoBack")->AddComponent<SceneSwitcher>(engine::KeyCode::Escape, "Menu");
}

void PhysicsDemoScene::OnUnload()
{
	// The other scenes have no gravity (top-down) and no debug view.
	engine::Physics::SetGravity({ 0.0f, 0.0f });
	engine::DebugDraw::SetEnabled(false);
}
