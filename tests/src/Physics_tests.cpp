#include <cstdint>
#include <memory>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <engine/components/BoxCollider.h>
#include <engine/components/CircleCollider.h>
#include <engine/components/Rigidbody.h>
#include <engine/core/DebugDraw.h>
#include <engine/physics/Physics.h>
#include <engine/world/Camera.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>

#include "facades/IPhysicsFacade.h"
#include "facades/IRenderFacade.h"
#include "mocks/MockPhysicsFacade.h"
#include "mocks/MockRenderFacade.h"
#include "mocks/SceneTestAccess.h"
#include "mocks/ServiceLocatorGuard.h"
#include "physics/FixedTimestep.h"

// Tests of the physics components and API with a fake physics facade. The real simulation
// with Box2D is tested in PhysicsFacade_tests.cpp.

namespace
{

	// Restores DebugDraw after a test, so one test cannot leave the debug view on for the next.
	struct DebugDrawGuard
	{
			DebugDrawGuard() { engine::DebugDraw::SetEnabled(true); }
			~DebugDrawGuard() { engine::DebugDraw::SetEnabled(false); }
	};

} // namespace

TEST_CASE("a collider without a Rigidbody becomes a static body", "[US14][Minimum]")
{
	test::MockPhysicsFacade physics;
	test::ServiceLocatorGuard<engine::IPhysicsFacade> guard(&physics);

	engine::Scene scene;
	engine::GameObject* wall = scene.CreateGameObject("Wall");
	wall->GetTransform().position = { 100.0f, 50.0f };
	auto* box = wall->AddComponent<engine::BoxCollider>();
	box->width = 64.0f;
	box->height = 16.0f;

	engine::SceneTestAccess::Update(scene);

	REQUIRE(physics.GetBodyCount() == 1);
	const auto& body = physics.bodies.begin()->second;
	REQUIRE(body.description.type == engine::BodyType::Static);
	REQUIRE(body.description.owner == wall);
	REQUIRE(body.description.shape.kind == engine::ColliderShape::Box);
	REQUIRE(body.description.shape.width == Catch::Approx(64.0f));
	REQUIRE(body.description.shape.height == Catch::Approx(16.0f));
}

TEST_CASE("a Rigidbody with a collider makes one dynamic body with that shape", "[US14][Minimum]")
{
	test::MockPhysicsFacade physics;
	test::ServiceLocatorGuard<engine::IPhysicsFacade> guard(&physics);

	engine::Scene scene;
	engine::GameObject* ball = scene.CreateGameObject("Ball");
	auto* body = ball->AddComponent<engine::Rigidbody>();
	body->mass = 3.0f;
	auto* circle = ball->AddComponent<engine::CircleCollider>();
	circle->radius = 12.0f;

	engine::SceneTestAccess::Update(scene);

	REQUIRE(body->HasBody());
	REQUIRE(physics.GetBodyCount() == 1); // not one body for the Rigidbody and another for the collider
	const auto& created = physics.bodies.begin()->second;
	REQUIRE(created.description.type == engine::BodyType::Dynamic);
	REQUIRE(created.description.mass == Catch::Approx(3.0f));
	REQUIRE(created.description.shape.kind == engine::ColliderShape::Circle);
	REQUIRE(created.description.shape.radius == Catch::Approx(12.0f));
}

TEST_CASE("the order of the components does not matter", "[US14][Minimum]")
{
	test::MockPhysicsFacade physics;
	test::ServiceLocatorGuard<engine::IPhysicsFacade> guard(&physics);

	engine::Scene scene;
	engine::GameObject* first = scene.CreateGameObject("ColliderFirst");
	first->AddComponent<engine::BoxCollider>();
	auto* firstBody = first->AddComponent<engine::Rigidbody>();

	engine::GameObject* second = scene.CreateGameObject("RigidbodyFirst");
	auto* secondBody = second->AddComponent<engine::Rigidbody>();
	second->AddComponent<engine::BoxCollider>();

	engine::SceneTestAccess::Update(scene);

	REQUIRE(firstBody->HasBody());
	REQUIRE(secondBody->HasBody());
	REQUIRE(physics.GetBodyCount() == 2);
	for (const auto& entry : physics.bodies)
		REQUIRE(entry.second.description.type == engine::BodyType::Dynamic);
}

TEST_CASE("the properties of the collider reach the physics world", "[US14][Medium]")
{
	test::MockPhysicsFacade physics;
	test::ServiceLocatorGuard<engine::IPhysicsFacade> guard(&physics);

	constexpr std::uint32_t PlayerLayer = 1u << 1;
	constexpr std::uint32_t EnemyLayer = 1u << 2;

	engine::Scene scene;
	engine::GameObject* object = scene.CreateGameObject("Zone");
	auto* collider = object->AddComponent<engine::BoxCollider>();
	collider->isTrigger = true;
	collider->friction = 0.9f;
	collider->restitution = 0.7f;
	collider->offset = { 4.0f, -2.0f };
	collider->layer = PlayerLayer;
	collider->collidesWith = EnemyLayer;

	engine::SceneTestAccess::Update(scene);

	const auto& shape = physics.bodies.begin()->second.description.shape;
	REQUIRE(shape.isTrigger);
	REQUIRE(shape.friction == Catch::Approx(0.9f));
	REQUIRE(shape.restitution == Catch::Approx(0.7f));
	REQUIRE(shape.offset.x == Catch::Approx(4.0f));
	REQUIRE(shape.offset.y == Catch::Approx(-2.0f));
	REQUIRE(shape.layer == PlayerLayer);
	REQUIRE(shape.collidesWith == EnemyLayer);
}

TEST_CASE("body settings of the Rigidbody reach the physics world", "[US14][Minimum]")
{
	test::MockPhysicsFacade physics;
	test::ServiceLocatorGuard<engine::IPhysicsFacade> guard(&physics);

	engine::Scene scene;
	engine::GameObject* object = scene.CreateGameObject("Bullet");
	object->AddComponent<engine::BoxCollider>();
	auto* body = object->AddComponent<engine::Rigidbody>();
	body->bodyType = engine::BodyType::Kinematic;
	body->linearDamping = 2.0f;
	body->gravityScale = 0.0f;
	body->freezeRotation = true;
	body->isBullet = true;
	body->SetVelocity({ 10.0f, 20.0f }); // before the body exists: it starts with this speed

	engine::SceneTestAccess::Update(scene);

	const auto& created = physics.bodies.begin()->second.description;
	REQUIRE(created.type == engine::BodyType::Kinematic);
	REQUIRE(created.linearDamping == Catch::Approx(2.0f));
	REQUIRE(created.gravityScale == Catch::Approx(0.0f));
	REQUIRE(created.freezeRotation);
	REQUIRE(created.isBullet);
	REQUIRE(created.velocity.x == Catch::Approx(10.0f));
	REQUIRE(created.velocity.y == Catch::Approx(20.0f));
}

TEST_CASE("mass and velocity can be changed while the game runs", "[US14][Minimum]")
{
	test::MockPhysicsFacade physics;
	test::ServiceLocatorGuard<engine::IPhysicsFacade> guard(&physics);

	engine::Scene scene;
	engine::GameObject* object = scene.CreateGameObject("Crate");
	object->AddComponent<engine::BoxCollider>();
	auto* body = object->AddComponent<engine::Rigidbody>();
	engine::SceneTestAccess::Update(scene);

	body->SetMass(5.0f);
	body->SetVelocity({ 30.0f, -40.0f });
	body->AddImpulse({ 1.0f, 2.0f });
	body->SetBodyType(engine::BodyType::Kinematic);

	const auto& fake = physics.bodies.begin()->second;
	REQUIRE(fake.mass == Catch::Approx(5.0f));
	REQUIRE(body->mass == Catch::Approx(5.0f));
	REQUIRE(body->GetVelocity().x == Catch::Approx(30.0f));
	REQUIRE(body->GetVelocity().y == Catch::Approx(-40.0f));
	REQUIRE(fake.impulse.y == Catch::Approx(2.0f));
	REQUIRE(fake.type == engine::BodyType::Kinematic);
}

TEST_CASE("a mass of zero or less is refused", "[US14][Minimum]")
{
	test::MockPhysicsFacade physics;
	test::ServiceLocatorGuard<engine::IPhysicsFacade> guard(&physics);

	engine::Scene scene;
	engine::GameObject* object = scene.CreateGameObject("Crate");
	object->AddComponent<engine::BoxCollider>();
	auto* body = object->AddComponent<engine::Rigidbody>();
	body->mass = 2.0f;
	engine::SceneTestAccess::Update(scene);

	body->SetMass(0.0f);
	body->SetMass(-4.0f);

	REQUIRE(body->mass == Catch::Approx(2.0f));
	REQUIRE(physics.bodies.begin()->second.mass == Catch::Approx(2.0f));
}

TEST_CASE("a Rigidbody without a collider takes no part in physics", "[US14][Minimum]")
{
	test::MockPhysicsFacade physics;
	test::ServiceLocatorGuard<engine::IPhysicsFacade> guard(&physics);

	engine::Scene scene;
	engine::GameObject* object = scene.CreateGameObject("Empty");
	auto* body = object->AddComponent<engine::Rigidbody>();

	engine::SceneTestAccess::Update(scene);

	REQUIRE_FALSE(body->HasBody());
	REQUIRE(physics.GetBodyCount() == 0);
	body->SetVelocity({ 5.0f, 0.0f }); // does not crash
	REQUIRE(body->GetVelocity().x == Catch::Approx(5.0f));
}

TEST_CASE("destroying an object removes its body", "[US14][Minimum]")
{
	test::MockPhysicsFacade physics;
	test::ServiceLocatorGuard<engine::IPhysicsFacade> guard(&physics);

	engine::Scene scene;
	engine::GameObject* crate = scene.CreateGameObject("Crate");
	crate->AddComponent<engine::BoxCollider>();
	crate->AddComponent<engine::Rigidbody>();
	engine::GameObject* wall = scene.CreateGameObject("Wall");
	wall->AddComponent<engine::BoxCollider>();
	engine::SceneTestAccess::Update(scene);
	REQUIRE(physics.GetBodyCount() == 2);

	scene.Destroy(crate);
	engine::SceneTestAccess::EndFrame(scene);
	REQUIRE(physics.GetBodyCount() == 1);

	scene.Destroy(wall); // a static body goes away too
	engine::SceneTestAccess::EndFrame(scene);
	REQUIRE(physics.GetBodyCount() == 0);
	REQUIRE(physics.destroyCount == 2);
}

TEST_CASE("components work without a physics service", "[US14][Minimum]")
{
	engine::Scene scene;
	engine::GameObject* object = scene.CreateGameObject("Crate");
	object->AddComponent<engine::BoxCollider>();
	auto* body = object->AddComponent<engine::Rigidbody>();

	engine::SceneTestAccess::Update(scene);
	body->SetMass(2.0f);
	body->AddImpulse({ 1.0f, 1.0f });
	engine::SceneTestAccess::EndFrame(scene);

	REQUIRE_FALSE(body->HasBody());

	engine::RaycastHit hit;
	REQUIRE_FALSE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 1.0f, 0.0f }, 100.0f, hit));
	engine::Physics::SetGravity({ 0.0f, 1.0f }); // does not crash either
}

TEST_CASE("Physics forwards gravity and raycasts to the physics world", "[US14][Maximum]")
{
	test::MockPhysicsFacade physics;
	test::ServiceLocatorGuard<engine::IPhysicsFacade> guard(&physics);

	engine::Physics::SetGravity({ 0.0f, 900.0f });
	REQUIRE(physics.gravity.y == Catch::Approx(900.0f));

	engine::GameObject target;
	engine::GameObject self;
	physics.raycastResult = true;
	physics.raycastToReturn.object = &target;
	physics.raycastToReturn.point = { 50.0f, 0.0f };
	physics.raycastToReturn.normal = { -1.0f, 0.0f };
	physics.raycastToReturn.distance = 50.0f;

	engine::RaycastHit hit;
	const bool found = engine::Physics::Raycast({ 1.0f, 2.0f }, { 0.0f, 3.0f }, 200.0f, hit, 1u << 3, &self);

	REQUIRE(found);
	REQUIRE(hit.object == &target);
	REQUIRE(hit.point.x == Catch::Approx(50.0f));
	REQUIRE(hit.normal.x == Catch::Approx(-1.0f));
	REQUIRE(hit.distance == Catch::Approx(50.0f));
	REQUIRE(physics.lastRayOrigin.y == Catch::Approx(2.0f));
	REQUIRE(physics.lastRayDirection.y == Catch::Approx(3.0f));
	REQUIRE(physics.lastRayDistance == Catch::Approx(200.0f));
	REQUIRE(physics.lastRayMask == (1u << 3));
	REQUIRE(physics.lastRayIgnore == &self);

	physics.raycastResult = false;
	engine::RaycastHit untouched;
	REQUIRE_FALSE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 1.0f, 0.0f }, 10.0f, untouched));
	REQUIRE(untouched.object == nullptr);
	REQUIRE(physics.lastRayMask == engine::PhysicsLayer::All); // default: every layer
}

// Fixed timestep (US14 Medium)

TEST_CASE("physics runs in whole steps of a fixed length", "[US14][Medium]")
{
	constexpr float Step = 1.0f / 60.0f;
	float accumulator = 0.0f;

	// A frame of 55 ms is three steps of 16.7 ms, and 5 ms is left over.
	REQUIRE(engine::ConsumeFixedSteps(accumulator, 0.055f, Step) == 3);
	REQUIRE(accumulator == Catch::Approx(0.055f - 3.0f * Step).margin(1e-6));

	// The leftover is used in the next frame: 5 ms left + 12 ms is one step.
	REQUIRE(engine::ConsumeFixedSteps(accumulator, 0.012f, Step) == 1);

	// A frame that is shorter than one step runs none, but the time is not lost.
	float shortAccumulator = 0.0f;
	REQUIRE(engine::ConsumeFixedSteps(shortAccumulator, 0.01f, Step) == 0);
	REQUIRE(engine::ConsumeFixedSteps(shortAccumulator, 0.01f, Step) == 1);
}

TEST_CASE("physics follows the time scale", "[US14][Medium]")
{
	constexpr float Step = 1.0f / 60.0f;
	constexpr float FrameTime = 1.0f / 30.0f; // a game running at 30 frames per second

	// Engine passes Clock::GetDeltaTime(), which is already multiplied by the time scale (US06).
	float normal = 0.0f;
	float fast = 0.0f;
	float slow = 0.0f;
	float paused = 0.0f;
	int normalSteps = 0;
	int fastSteps = 0;
	int slowSteps = 0;
	int pausedSteps = 0;
	for (int frame = 0; frame < 30; ++frame) // one second of real time
	{
		normalSteps += engine::ConsumeFixedSteps(normal, FrameTime * 1.0f, Step);
		fastSteps += engine::ConsumeFixedSteps(fast, FrameTime * 2.0f, Step);
		slowSteps += engine::ConsumeFixedSteps(slow, FrameTime * 0.5f, Step);
		pausedSteps += engine::ConsumeFixedSteps(paused, FrameTime * 0.0f, Step);
	}

	REQUIRE(normalSteps == Catch::Approx(60).margin(1));
	REQUIRE(fastSteps == Catch::Approx(120).margin(1)); // twice as fast
	REQUIRE(slowSteps == Catch::Approx(30).margin(1));  // half as fast
	REQUIRE(pausedSteps == 0);                          // standing still
}

TEST_CASE("a very long frame cannot freeze the game", "[US14][Medium]")
{
	constexpr float Step = 1.0f / 60.0f;
	float accumulator = 0.0f;

	// 10 seconds in one frame (a breakpoint, window being dragged): at most 0.25 s of steps is caught up.
	const int steps = engine::ConsumeFixedSteps(accumulator, 10.0f, Step);

	REQUIRE(steps <= 15);
	REQUIRE(steps >= 14);
	REQUIRE(accumulator < Step);
}

TEST_CASE("a negative time or a fixed step of zero gives no steps", "[US14][Medium]")
{
	float accumulator = 0.0f;
	REQUIRE(engine::ConsumeFixedSteps(accumulator, -1.0f, 1.0f / 60.0f) == 0);
	REQUIRE(engine::ConsumeFixedSteps(accumulator, 1.0f, 0.0f) == 0);
}

// Debug view (US14 Maximum)

TEST_CASE("the debug view draws the outline of a box collider", "[US14][Maximum]")
{
	DebugDrawGuard debug;
	engine::Scene scene;
	engine::GameObject* wall = scene.CreateGameObject("Wall");
	wall->AddComponent<engine::BoxCollider>();

	engine::SceneTestAccess::Render(scene);

	REQUIRE(engine::DebugDraw::GetLineCount() == 4);
}

TEST_CASE("the debug view draws a circle with a line for the rotation", "[US14][Maximum]")
{
	DebugDrawGuard debug;
	engine::Scene scene;
	engine::GameObject* ball = scene.CreateGameObject("Ball");
	ball->AddComponent<engine::CircleCollider>();

	engine::SceneTestAccess::Render(scene);

	REQUIRE(engine::DebugDraw::GetLineCount() > 8); // a polygon with many segments
}

TEST_CASE("the debug view shows every collider in the scene", "[US14][Maximum]")
{
	DebugDrawGuard debug;
	engine::Scene scene;
	for (int index = 0; index < 5; ++index)
		scene.CreateGameObject("Box")->AddComponent<engine::BoxCollider>();
	engine::GameObject* trigger = scene.CreateGameObject("Zone");
	trigger->AddComponent<engine::BoxCollider>()->isTrigger = true; // triggers are visible too

	engine::SceneTestAccess::Render(scene);

	REQUIRE(engine::DebugDraw::GetLineCount() == 6 * 4);
}

TEST_CASE("the debug view is off by default and draws nothing then", "[US14][Maximum]")
{
	engine::DebugDraw::SetEnabled(false);
	engine::Scene scene;
	scene.CreateGameObject("Wall")->AddComponent<engine::BoxCollider>();

	engine::SceneTestAccess::Render(scene);

	REQUIRE(engine::DebugDraw::GetLineCount() == 0);
}

TEST_CASE("the debug view skips colliders that are far from the camera", "[US14][Maximum]")
{
	DebugDrawGuard debug;
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	engine::Scene scene;
	engine::Camera* camera = scene.CreateGameObject<engine::Camera>("Camera");
	scene.SetMainCamera(camera);
	engine::GameObject* near = scene.CreateGameObject("Near");
	near->GetTransform().position = { 100.0f, 100.0f };
	near->AddComponent<engine::BoxCollider>();
	engine::GameObject* far = scene.CreateGameObject("Far");
	far->GetTransform().position = { 50000.0f, 50000.0f };
	far->AddComponent<engine::BoxCollider>();

	engine::SceneTestAccess::Render(scene);

	REQUIRE(engine::DebugDraw::GetLineCount() == 4); // only the near one: a level has hundreds of colliders
}
