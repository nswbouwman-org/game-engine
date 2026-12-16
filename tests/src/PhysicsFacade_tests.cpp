#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <engine/components/BoxCollider.h>
#include <engine/components/CircleCollider.h>
#include <engine/components/Rigidbody.h>
#include <engine/events/CollisionEvent.h>
#include <engine/events/IEventListener.h>
#include <engine/physics/Physics.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>

#include "facades/PhysicsFacade.h"
#include "mocks/SceneTestAccess.h"
#include "mocks/ServiceLocatorGuard.h"
#include "services/EventQueue.h"

// Tests of the real simulation: PhysicsFacade with Box2D, driven like Engine does
// (scene update, a fixed physics step, then the events are dispatched).
// Positions are in pixels, y increases downward.

namespace
{

	constexpr float FixedStep = 1.0f / 60.0f;

	struct SeenCollision
	{
			engine::GameObject* a = nullptr;
			engine::GameObject* b = nullptr;
			engine::CollisionEvent::Phase phase = engine::CollisionEvent::Phase::Enter;
			bool isTrigger = false;
	};

	class CollisionRecorder : public engine::IEventListener
	{
		public:
			explicit CollisionRecorder(engine::EventQueue& queue)
			{
				queue.Subscribe(engine::EventType::Collision, this);
			}

			void OnEvent(const engine::Event& event) override
			{
				const auto& collision = static_cast<const engine::CollisionEvent&>(event);
				seen.push_back({ collision.a, collision.b, collision.phase, collision.isTrigger });
			}

			// Collisions between exactly these two objects (in either order).
			int Count(const engine::GameObject* first, const engine::GameObject* second,
				engine::CollisionEvent::Phase phase, bool isTrigger = false) const
			{
				int count = 0;
				for (const SeenCollision& collision : seen)
				{
					const bool samePair = (collision.a == first && collision.b == second) ||
										  (collision.a == second && collision.b == first);
					if (samePair && collision.phase == phase && collision.isTrigger == isTrigger)
						++count;
				}
				return count;
			}

			std::vector<SeenCollision> seen;
	};

	// A small world: the real facade, the event queue and a scene.
	struct World
	{
			engine::EventQueue queue;
			engine::PhysicsFacade physics{ queue };
			test::ServiceLocatorGuard<engine::IPhysicsFacade> guard{ &physics };
			CollisionRecorder recorder{ queue };
			engine::Scene scene; // last: it is destroyed first, while the facade still exists

			// One frame of the game loop, like Engine::Run.
			void Step(int frames = 1)
			{
				for (int frame = 0; frame < frames; ++frame)
				{
					engine::SceneTestAccess::Update(scene, FixedStep);
					physics.Step(FixedStep);
					queue.Dispatch();
					engine::SceneTestAccess::EndFrame(scene);
				}
			}

			engine::GameObject* AddWall(engine::Point position, float width, float height)
			{
				engine::GameObject* wall = scene.CreateGameObject("Wall");
				wall->GetTransform().position = position;
				auto* box = wall->AddComponent<engine::BoxCollider>();
				box->width = width;
				box->height = height;
				return wall;
			}

			engine::GameObject* AddBox(engine::Point position, float size, float mass = 1.0f)
			{
				engine::GameObject* object = scene.CreateGameObject("Box");
				object->GetTransform().position = position;
				auto* box = object->AddComponent<engine::BoxCollider>();
				box->width = size;
				box->height = size;
				object->AddComponent<engine::Rigidbody>()->mass = mass;
				return object;
			}

			engine::GameObject* AddBall(engine::Point position, float radius, float mass = 1.0f)
			{
				engine::GameObject* object = scene.CreateGameObject("Ball");
				object->GetTransform().position = position;
				object->AddComponent<engine::CircleCollider>()->radius = radius;
				object->AddComponent<engine::Rigidbody>()->mass = mass;
				return object;
			}
	};

	engine::Rigidbody* BodyOf(engine::GameObject* object)
	{
		return object->GetComponent<engine::Rigidbody>();
	}

	float X(const engine::GameObject* object)
	{
		return object->GetWorldPosition().x;
	}

	float Y(const engine::GameObject* object)
	{
		return object->GetWorldPosition().y;
	}

} // namespace

// Minimum

TEST_CASE("a box cannot walk through a wall", "[US14][Minimum]")
{
	World world;
	// The wall is 32 wide and its left side is at x = 184. The box is 32 wide, so it must stop at x = 168.
	world.AddWall({ 200.0f, 0.0f }, 32.0f, 400.0f);
	engine::GameObject* player = world.AddBox({ 0.0f, 0.0f }, 32.0f);
	world.Step(); // creates the bodies
	BodyOf(player)->SetVelocity({ 300.0f, 0.0f });

	float furthest = 0.0f;
	for (int frame = 0; frame < 180; ++frame)
	{
		world.Step();
		furthest = std::max(furthest, X(player));
	}

	REQUIRE(furthest < 175.0f); // never (really) inside the wall: at most a few pixels of overlap
	REQUIRE(furthest > 160.0f); // but it did reach it
}

TEST_CASE("a circle cannot walk through a wall", "[US14][Minimum]")
{
	World world;
	world.AddWall({ 200.0f, 0.0f }, 32.0f, 400.0f);
	engine::GameObject* ball = world.AddBall({ 0.0f, 0.0f }, 16.0f);
	world.Step();
	BodyOf(ball)->SetVelocity({ 300.0f, 0.0f });

	float furthest = 0.0f;
	for (int frame = 0; frame < 180; ++frame)
	{
		world.Step();
		furthest = std::max(furthest, X(ball));
	}

	REQUIRE(furthest < 175.0f); // a few pixels of overlap at most
	REQUIRE(furthest > 160.0f);
}

TEST_CASE("a ball bounces off a wall", "[US14][Minimum]")
{
	World world;
	engine::GameObject* wall = world.AddWall({ 200.0f, 0.0f }, 32.0f, 400.0f);
	wall->GetComponent<engine::BoxCollider>()->restitution = 1.0f;
	engine::GameObject* ball = world.AddBall({ 0.0f, 0.0f }, 16.0f);
	ball->GetComponent<engine::CircleCollider>()->restitution = 1.0f;
	world.Step();
	BodyOf(ball)->SetVelocity({ 300.0f, 0.0f });

	world.Step(120);

	// It flies back: no energy is lost with a restitution of 1.
	REQUIRE(BodyOf(ball)->GetVelocity().x < -250.0f);
	REQUIRE(X(ball) < 170.0f);
}

TEST_CASE("a heavy crate is pushed less far than a light crate", "[US14][Minimum]")
{
	auto speedAfterHit = [](float crateMass)
	{
		World world;
		engine::GameObject* crate = world.AddBox({ 100.0f, 0.0f }, 32.0f, crateMass);
		engine::GameObject* pusher = world.AddBox({ 0.0f, 0.0f }, 32.0f, 2.0f);
		world.Step();
		BodyOf(pusher)->SetVelocity({ 200.0f, 0.0f });
		world.Step(40);
		return BodyOf(crate)->GetVelocity().x;
	};

	const float light = speedAfterHit(0.5f);
	const float heavy = speedAfterHit(20.0f);

	REQUIRE(light > 0.0f);
	REQUIRE(heavy > 0.0f);
	REQUIRE(light > heavy * 2.0f);
}

TEST_CASE("a faster object hits harder", "[US14][Minimum]")
{
	auto crateSpeed = [](float pusherSpeed)
	{
		World world;
		engine::GameObject* crate = world.AddBox({ 100.0f, 0.0f }, 32.0f, 1.0f);
		engine::GameObject* pusher = world.AddBox({ 0.0f, 0.0f }, 32.0f, 1.0f);
		world.Step();
		BodyOf(pusher)->SetVelocity({ pusherSpeed, 0.0f });
		world.Step(60);
		return BodyOf(crate)->GetVelocity().x;
	};

	REQUIRE(crateSpeed(400.0f) > crateSpeed(100.0f) * 2.0f);
}

TEST_CASE("the mass of a body can be changed while the game runs", "[US14][Minimum]")
{
	auto crateSpeed = [](bool makeHeavy)
	{
		World world;
		engine::GameObject* crate = world.AddBox({ 100.0f, 0.0f }, 32.0f, 1.0f);
		engine::GameObject* pusher = world.AddBox({ 0.0f, 0.0f }, 32.0f, 2.0f);
		world.Step();
		if (makeHeavy)
			BodyOf(crate)->SetMass(50.0f);
		BodyOf(pusher)->SetVelocity({ 200.0f, 0.0f });
		world.Step(40);
		return BodyOf(crate)->GetVelocity().x;
	};

	REQUIRE(crateSpeed(false) > crateSpeed(true) * 2.0f);
}

TEST_CASE("a stack of 10 crates stays standing", "[US14][Minimum]")
{
	World world;
	engine::Physics::SetGravity({ 0.0f, 900.0f });  // pixels per second squared, downward
	world.AddWall({ 0.0f, 100.0f }, 400.0f, 40.0f); // floor, top side at y = 80

	std::vector<engine::GameObject*> crates;
	for (int index = 0; index < 10; ++index)
	{
		// The first crate rests on the floor (center 64 above 80), the others on top of each other.
		crates.push_back(world.AddBox({ 0.0f, 64.0f - 32.0f * static_cast<float>(index) }, 32.0f));
	}

	world.Step(600); // 10 seconds

	for (int index = 0; index < 10; ++index)
	{
		const float expectedY = 64.0f - 32.0f * static_cast<float>(index);
		INFO("crate " << index);
		REQUIRE(std::abs(Y(crates[index]) - expectedY) < 3.0f);
		REQUIRE(std::abs(X(crates[index])) < 3.0f); // the tower did not fall over
	}
}

TEST_CASE("a crate falls with gravity and comes to rest on the floor", "[US14][Minimum]")
{
	World world;
	engine::Physics::SetGravity({ 0.0f, 900.0f });
	world.AddWall({ 0.0f, 200.0f }, 400.0f, 40.0f); // top side at y = 180
	engine::GameObject* crate = world.AddBox({ 0.0f, 0.0f }, 32.0f);

	world.Step(1);
	const float afterOneFrame = Y(crate);
	world.Step(300);

	REQUIRE(afterOneFrame > 0.0f);                            // it moved down at once
	REQUIRE(std::abs(Y(crate) - 164.0f) < 2.0f);              // 180 - half of 32
	REQUIRE(std::abs(BodyOf(crate)->GetVelocity().y) < 5.0f); // and it is still
}

TEST_CASE("the game gets a message at the start and the end of a collision", "[US14][Minimum]")
{
	World world;
	engine::Physics::SetGravity({ 0.0f, 900.0f });
	engine::GameObject* floor = world.AddWall({ 0.0f, 200.0f }, 400.0f, 40.0f);
	engine::GameObject* crate = world.AddBox({ 0.0f, 100.0f }, 32.0f);

	world.Step(120); // the crate falls and lands
	REQUIRE(world.recorder.Count(floor, crate, engine::CollisionEvent::Phase::Enter) == 1);
	REQUIRE(world.recorder.Count(floor, crate, engine::CollisionEvent::Phase::Exit) == 0);

	BodyOf(crate)->SetVelocity({ 0.0f, -400.0f }); // thrown up
	world.Step(10);
	REQUIRE(world.recorder.Count(floor, crate, engine::CollisionEvent::Phase::Exit) == 1);
}

TEST_CASE("a collision between two moving objects is reported once", "[US14][Minimum]")
{
	World world;
	engine::GameObject* left = world.AddBall({ 0.0f, 0.0f }, 16.0f);
	engine::GameObject* right = world.AddBall({ 100.0f, 0.0f }, 16.0f);
	world.Step();
	BodyOf(left)->SetVelocity({ 200.0f, 0.0f });
	BodyOf(right)->SetVelocity({ -200.0f, 0.0f });

	world.Step(30);

	REQUIRE(world.recorder.Count(left, right, engine::CollisionEvent::Phase::Enter) == 1);
}

TEST_CASE("the position and rotation of the Transform follow the body", "[US14][Minimum]")
{
	World world;
	engine::GameObject* ball = world.AddBall({ 10.0f, 20.0f }, 16.0f);
	world.Step();
	BodyOf(ball)->SetVelocity({ 60.0f, 0.0f }); // 60 pixels per second

	world.Step(60); // one second

	REQUIRE(X(ball) == Catch::Approx(70.0f).margin(1.5f));
	REQUIRE(Y(ball) == Catch::Approx(20.0f).margin(0.01f));
}

TEST_CASE("a body of a child object moves relative to its parent", "[US14][Minimum]")
{
	World world;
	engine::GameObject* parent = world.scene.CreateGameObject("Parent");
	parent->GetTransform().position = { 1000.0f, 500.0f };
	engine::GameObject* child = world.AddBall({ 10.0f, 0.0f }, 16.0f); // local position
	child->SetParent(parent);
	world.Step();
	BodyOf(child)->SetVelocity({ 60.0f, 0.0f });

	world.Step(60);

	REQUIRE(child->GetWorldPosition().x == Catch::Approx(1070.0f).margin(1.5f));
	REQUIRE(child->GetTransform().position.x == Catch::Approx(70.0f).margin(1.5f)); // still relative
}

TEST_CASE("a box that hits a corner turns, unless its rotation is frozen", "[US14][Minimum]")
{
	auto rotationAfterHit = [](bool freeze)
	{
		World world;
		engine::Physics::SetGravity({ 0.0f, 900.0f });
		world.AddWall({ 0.0f, 200.0f }, 400.0f, 40.0f);
		engine::GameObject* crate = world.AddBox({ 0.0f, 100.0f }, 32.0f);
		crate->GetTransform().rotation = 30.0f; // lands on a corner
		BodyOf(crate)->freezeRotation = freeze;
		world.Step(180);
		return crate->GetTransform().rotation;
	};

	REQUIRE(std::abs(rotationAfterHit(true) - 30.0f) < 0.01f);
	REQUIRE(std::abs(rotationAfterHit(false) - 30.0f) > 5.0f);
}

TEST_CASE("a body that is moved from code is moved in the physics world too", "[US14][Minimum]")
{
	World world;
	engine::GameObject* ball = world.AddBall({ 0.0f, 0.0f }, 16.0f);
	world.Step();
	BodyOf(ball)->SetVelocity({ 60.0f, 0.0f });
	world.Step(10);

	ball->GetTransform().position = { 500.0f, 300.0f }; // a teleport, for example a respawn
	world.Step(60);

	REQUIRE(X(ball) == Catch::Approx(560.0f).margin(2.0f)); // it continues from the new place
	REQUIRE(Y(ball) == Catch::Approx(300.0f).margin(0.5f));
}

TEST_CASE("destroying an object that touches something does not crash", "[US14][Minimum]")
{
	World world;
	engine::Physics::SetGravity({ 0.0f, 900.0f });
	engine::GameObject* floor = world.AddWall({ 0.0f, 200.0f }, 400.0f, 40.0f);
	engine::GameObject* crate = world.AddBox({ 0.0f, 100.0f }, 32.0f);
	world.Step(120);
	REQUIRE(world.physics.GetBodyCount() == 2);

	world.scene.Destroy(crate);
	world.Step(5);
	world.scene.Destroy(floor);
	world.Step(5);

	REQUIRE(world.physics.GetBodyCount() == 0);
}

TEST_CASE("many bodies run without problems", "[US14][Minimum]")
{
	World world;
	engine::Physics::SetGravity({ 0.0f, 900.0f });
	world.AddWall({ 0.0f, 400.0f }, 2000.0f, 40.0f);
	for (int index = 0; index < 200; ++index)
	{
		const float column = static_cast<float>(index % 20);
		const float row = static_cast<float>(index / 20);
		world.AddBox({ column * 34.0f - 340.0f, 300.0f - row * 34.0f }, 32.0f);
	}

	world.Step(300);

	REQUIRE(world.physics.GetBodyCount() == 201);
}

// Medium

TEST_CASE("a trigger reports who enters and leaves but does not block", "[US14][Medium]")
{
	World world;
	engine::GameObject* zone = world.scene.CreateGameObject("Zone");
	zone->GetTransform().position = { 200.0f, 0.0f };
	auto* trigger = zone->AddComponent<engine::BoxCollider>();
	trigger->width = 64.0f;
	trigger->height = 200.0f;
	trigger->isTrigger = true;
	engine::GameObject* player = world.AddBox({ 0.0f, 0.0f }, 32.0f);
	world.Step();
	BodyOf(player)->SetVelocity({ 200.0f, 0.0f });

	world.Step(180); // three seconds: 600 pixels

	REQUIRE(X(player) > 400.0f); // it went right through
	REQUIRE(world.recorder.Count(zone, player, engine::CollisionEvent::Phase::Enter, true) == 1);
	REQUIRE(world.recorder.Count(zone, player, engine::CollisionEvent::Phase::Exit, true) == 1);
	// A trigger is not a collision: there are no normal collision events.
	REQUIRE(world.recorder.Count(zone, player, engine::CollisionEvent::Phase::Enter, false) == 0);
}

TEST_CASE("the first object of a trigger event is the trigger", "[US14][Medium]")
{
	World world;
	engine::GameObject* zone = world.scene.CreateGameObject("Zone");
	zone->AddComponent<engine::BoxCollider>()->isTrigger = true;
	engine::GameObject* visitor = world.AddBall({ 0.0f, 0.0f }, 8.0f);

	world.Step(3);

	REQUIRE_FALSE(world.recorder.seen.empty());
	const SeenCollision& first = world.recorder.seen.front();
	REQUIRE(first.isTrigger);
	REQUIRE(first.a == zone);
	REQUIRE(first.b == visitor);
}

TEST_CASE("a trigger on a moving object detects a wall", "[US14][Medium]")
{
	World world;
	engine::GameObject* wall = world.AddWall({ 200.0f, 0.0f }, 32.0f, 400.0f);
	engine::GameObject* sensor = world.scene.CreateGameObject("Sensor");
	sensor->GetTransform().position = { 0.0f, 0.0f };
	sensor->AddComponent<engine::BoxCollider>()->isTrigger = true;
	sensor->AddComponent<engine::Rigidbody>()->bodyType = engine::BodyType::Kinematic;
	world.Step();
	BodyOf(sensor)->SetVelocity({ 200.0f, 0.0f });

	world.Step(120);

	REQUIRE(X(sensor) > 300.0f); // not blocked
	REQUIRE(world.recorder.Count(sensor, wall, engine::CollisionEvent::Phase::Enter, true) == 1);
}

TEST_CASE("a kinematic body is moved from code and not by gravity or hits", "[US14][Medium]")
{
	World world;
	engine::Physics::SetGravity({ 0.0f, 900.0f });
	engine::GameObject* platform = world.AddBox({ 0.0f, 0.0f }, 64.0f, 5.0f);
	BodyOf(platform)->bodyType = engine::BodyType::Kinematic;
	engine::GameObject* crate = world.AddBox({ 100.0f, -50.0f }, 32.0f);
	world.Step();
	BodyOf(platform)->SetVelocity({ 100.0f, 0.0f });

	world.Step(60);

	REQUIRE(X(platform) == Catch::Approx(100.0f).margin(2.0f));
	REQUIRE(Y(platform) == Catch::Approx(0.0f).margin(0.01f)); // no gravity on it
	REQUIRE(Y(crate) > -50.0f);                                // gravity does move the crate
}

TEST_CASE("a kinematic body pushes a dynamic body out of its way", "[US14][Medium]")
{
	World world;
	engine::GameObject* pusher = world.AddBox({ 0.0f, 0.0f }, 32.0f);
	BodyOf(pusher)->bodyType = engine::BodyType::Kinematic;
	engine::GameObject* crate = world.AddBox({ 60.0f, 0.0f }, 32.0f, 1.0f);
	world.Step();
	BodyOf(pusher)->SetVelocity({ 100.0f, 0.0f });

	world.Step(60);

	REQUIRE(X(crate) > 100.0f);                                                     // pushed away
	REQUIRE(BodyOf(pusher)->GetVelocity().x == Catch::Approx(100.0f).margin(0.5f)); // pusher keeps its speed
}

TEST_CASE("the body type can be changed while the game runs", "[US14][Medium]")
{
	World world;
	engine::Physics::SetGravity({ 0.0f, 900.0f });
	engine::GameObject* crate = world.AddBox({ 0.0f, 0.0f }, 32.0f);
	world.Step(10);
	const float whileFalling = Y(crate);

	BodyOf(crate)->SetBodyType(engine::BodyType::Static);
	world.Step(30);

	REQUIRE(Y(crate) == Catch::Approx(whileFalling).margin(0.01f)); // frozen in place
}

TEST_CASE("collision layers decide what collides with what", "[US14][Medium]")
{
	constexpr std::uint32_t WallLayer = engine::PhysicsLayer::Default;
	constexpr std::uint32_t PlayerLayer = 1u << 1;
	constexpr std::uint32_t GhostLayer = 1u << 2;

	World world;
	engine::GameObject* wall = world.AddWall({ 200.0f, 0.0f }, 32.0f, 400.0f);
	wall->GetComponent<engine::BoxCollider>()->layer = WallLayer;

	engine::GameObject* player = world.AddBox({ 0.0f, -100.0f }, 32.0f);
	auto* playerCollider = player->GetComponent<engine::BoxCollider>();
	playerCollider->layer = PlayerLayer;
	playerCollider->collidesWith = WallLayer;

	engine::GameObject* ghost = world.AddBox({ 0.0f, 100.0f }, 32.0f);
	auto* ghostCollider = ghost->GetComponent<engine::BoxCollider>();
	ghostCollider->layer = GhostLayer;
	ghostCollider->collidesWith = 0; // ghosts go through everything

	world.Step();
	BodyOf(player)->SetVelocity({ 300.0f, 0.0f });
	BodyOf(ghost)->SetVelocity({ 300.0f, 0.0f });
	world.Step(180);

	REQUIRE(X(player) < 170.0f); // blocked by the wall
	REQUIRE(X(ghost) > 400.0f);  // went through
}

TEST_CASE("two colliders only touch when both want to", "[US14][Medium]")
{
	constexpr std::uint32_t LayerA = 1u << 1;
	constexpr std::uint32_t LayerB = 1u << 2;

	auto finalX = [](std::uint32_t bMask)
	{
		World world;
		engine::GameObject* wall = world.AddWall({ 200.0f, 0.0f }, 32.0f, 400.0f);
		auto* wallCollider = wall->GetComponent<engine::BoxCollider>();
		wallCollider->layer = LayerA;
		wallCollider->collidesWith = engine::PhysicsLayer::All;

		engine::GameObject* box = world.AddBox({ 0.0f, 0.0f }, 32.0f);
		auto* boxCollider = box->GetComponent<engine::BoxCollider>();
		boxCollider->layer = LayerB;
		boxCollider->collidesWith = bMask;
		world.Step();
		BodyOf(box)->SetVelocity({ 300.0f, 0.0f });
		world.Step(180);
		return X(box);
	};

	REQUIRE(finalX(LayerA) < 170.0f); // the box wants the wall, the wall wants everything
	REQUIRE(finalX(LayerB) > 400.0f); // the box does not want the wall: through
}

TEST_CASE("friction slows a sliding crate down", "[US14][Medium]")
{
	auto slideDistance = [](float friction)
	{
		World world;
		engine::Physics::SetGravity({ 0.0f, 900.0f });
		engine::GameObject* floor = world.AddWall({ 0.0f, 200.0f }, 4000.0f, 40.0f);
		floor->GetComponent<engine::BoxCollider>()->friction = friction;
		engine::GameObject* crate = world.AddBox({ 0.0f, 164.0f }, 32.0f);
		crate->GetComponent<engine::BoxCollider>()->friction = friction;
		world.Step();
		BodyOf(crate)->SetVelocity({ 300.0f, 0.0f });
		world.Step(60);
		return X(crate);
	};

	const float onIce = slideDistance(0.0f);
	const float onRubber = slideDistance(1.0f);

	REQUIRE(onIce > 280.0f);           // nothing slows it down
	REQUIRE(onRubber < onIce - 50.0f); // clearly shorter
}

TEST_CASE("restitution decides how high a ball bounces", "[US14][Medium]")
{
	auto reboundSpeed = [](float restitution)
	{
		World world;
		engine::Physics::SetGravity({ 0.0f, 900.0f });
		engine::GameObject* floor = world.AddWall({ 0.0f, 200.0f }, 400.0f, 40.0f);
		floor->GetComponent<engine::BoxCollider>()->restitution = restitution;
		engine::GameObject* ball = world.AddBall({ 0.0f, 100.0f }, 16.0f);
		ball->GetComponent<engine::CircleCollider>()->restitution = restitution;
		world.Step();

		float fastestUp = 0.0f;
		for (int frame = 0; frame < 120; ++frame)
		{
			world.Step();
			fastestUp = std::max(fastestUp, -BodyOf(ball)->GetVelocity().y);
		}
		return fastestUp;
	};

	REQUIRE(reboundSpeed(0.0f) < 20.0f);
	REQUIRE(reboundSpeed(0.8f) > 150.0f);
}

TEST_CASE("physics stands still when the game is paused", "[US14][Medium]")
{
	// Engine does not call Step while the clock is paused (see FixedTimestep). Nothing moves without a step.
	World world;
	engine::Physics::SetGravity({ 0.0f, 900.0f });
	engine::GameObject* crate = world.AddBox({ 0.0f, 0.0f }, 32.0f);
	world.Step(5);
	const float before = Y(crate);

	for (int frame = 0; frame < 30; ++frame)
	{
		engine::SceneTestAccess::Update(world.scene, 0.0f);
		world.queue.Dispatch();
	}

	REQUIRE(Y(crate) == Catch::Approx(before).margin(0.001f));
}

// Maximum

TEST_CASE("a raycast finds the first collider on its way", "[US14][Maximum]")
{
	World world;
	engine::GameObject* near = world.AddWall({ 300.0f, 0.0f }, 32.0f, 200.0f); // left side at 284
	world.AddWall({ 500.0f, 0.0f }, 32.0f, 200.0f);
	world.Step();

	engine::RaycastHit hit;
	const bool found = engine::Physics::Raycast({ 0.0f, 0.0f }, { 1.0f, 0.0f }, 1000.0f, hit);

	REQUIRE(found);
	REQUIRE(hit.object == near);
	REQUIRE(hit.distance == Catch::Approx(284.0f).margin(0.5f));
	REQUIRE(hit.point.x == Catch::Approx(284.0f).margin(0.5f));
	REQUIRE(hit.point.y == Catch::Approx(0.0f).margin(0.5f));
	REQUIRE(hit.normal.x == Catch::Approx(-1.0f).margin(0.01f)); // the wall faces the ray
	REQUIRE(hit.normal.y == Catch::Approx(0.0f).margin(0.01f));
}

TEST_CASE("a raycast does not need a normalized direction", "[US14][Maximum]")
{
	World world;
	engine::GameObject* wall = world.AddWall({ 300.0f, 0.0f }, 32.0f, 200.0f);
	world.Step();

	engine::RaycastHit hit;
	REQUIRE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 5.0f, 0.0f }, 1000.0f, hit));
	REQUIRE(hit.object == wall);
	REQUIRE(hit.distance == Catch::Approx(284.0f).margin(0.5f));
}

TEST_CASE("a raycast works in every direction", "[US14][Maximum]")
{
	World world;
	engine::GameObject* below = world.AddWall({ 0.0f, 200.0f }, 200.0f, 32.0f); // top side at 184
	world.Step();

	engine::RaycastHit hit;
	REQUIRE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 0.0f, 1.0f }, 500.0f, hit)); // y increases downward
	REQUIRE(hit.object == below);
	REQUIRE(hit.distance == Catch::Approx(184.0f).margin(0.5f));
	REQUIRE(hit.normal.y == Catch::Approx(-1.0f).margin(0.01f));

	REQUIRE_FALSE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 0.0f, -1.0f }, 500.0f, hit)); // nothing above
}

TEST_CASE("a raycast stops at the maximum distance", "[US14][Maximum]")
{
	World world;
	world.AddWall({ 300.0f, 0.0f }, 32.0f, 200.0f);
	world.Step();

	engine::RaycastHit hit;
	REQUIRE_FALSE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 1.0f, 0.0f }, 200.0f, hit));
	REQUIRE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 1.0f, 0.0f }, 290.0f, hit));
}

TEST_CASE("a raycast with no direction or no distance hits nothing", "[US14][Maximum]")
{
	World world;
	world.AddWall({ 300.0f, 0.0f }, 32.0f, 200.0f);
	world.Step();

	engine::RaycastHit hit;
	REQUIRE_FALSE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 0.0f, 0.0f }, 1000.0f, hit));
	REQUIRE_FALSE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 1.0f, 0.0f }, 0.0f, hit));
}

TEST_CASE("a raycast can ignore the object that shoots it", "[US14][Maximum]")
{
	World world;
	engine::GameObject* npc = world.AddBox({ 0.0f, 0.0f }, 32.0f); // the ray starts inside the NPC
	engine::GameObject* wall = world.AddWall({ 300.0f, 0.0f }, 32.0f, 200.0f);
	world.Step();

	engine::RaycastHit hit;
	REQUIRE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 1.0f, 0.0f }, 1000.0f, hit, engine::PhysicsLayer::All, npc));
	REQUIRE(hit.object == wall);
}

TEST_CASE("a raycast only hits the layers in the layer mask", "[US14][Maximum]")
{
	constexpr std::uint32_t WallLayer = engine::PhysicsLayer::Default;
	constexpr std::uint32_t PlayerLayer = 1u << 1;

	World world;
	engine::GameObject* wall = world.AddWall({ 200.0f, 0.0f }, 32.0f, 200.0f);
	wall->GetComponent<engine::BoxCollider>()->layer = WallLayer;
	engine::GameObject* player = world.AddWall({ 400.0f, 0.0f }, 32.0f, 200.0f);
	player->GetComponent<engine::BoxCollider>()->layer = PlayerLayer;
	world.Step();

	engine::RaycastHit hit;
	REQUIRE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 1.0f, 0.0f }, 1000.0f, hit, PlayerLayer));
	REQUIRE(hit.object == player); // looked through the wall, because the wall is not on the mask

	REQUIRE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 1.0f, 0.0f }, 1000.0f, hit, WallLayer));
	REQUIRE(hit.object == wall);

	REQUIRE_FALSE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 1.0f, 0.0f }, 1000.0f, hit, 1u << 5));
}

TEST_CASE("a raycast does not see triggers", "[US14][Maximum]")
{
	World world;
	engine::GameObject* zone = world.scene.CreateGameObject("Zone");
	zone->GetTransform().position = { 100.0f, 0.0f };
	zone->AddComponent<engine::BoxCollider>()->isTrigger = true;
	engine::GameObject* wall = world.AddWall({ 300.0f, 0.0f }, 32.0f, 200.0f);
	world.Step();

	engine::RaycastHit hit;
	REQUIRE(engine::Physics::Raycast({ 0.0f, 0.0f }, { 1.0f, 0.0f }, 1000.0f, hit));
	REQUIRE(hit.object == wall);
}

TEST_CASE("a raycast sees a rotated collider", "[US14][Maximum]")
{
	World world;
	engine::GameObject* wall = world.scene.CreateGameObject("Wall");
	wall->GetTransform().position = { 300.0f, 0.0f };
	wall->GetTransform().rotation = 90.0f;
	auto* box = wall->AddComponent<engine::BoxCollider>();
	box->width = 200.0f; // after turning 90 degrees this is the height
	box->height = 10.0f; // and this is the width: left side at 295
	world.Step();

	engine::RaycastHit hit;
	REQUIRE(engine::Physics::Raycast({ 0.0f, 50.0f }, { 1.0f, 0.0f }, 1000.0f, hit));
	REQUIRE(hit.distance == Catch::Approx(295.0f).margin(0.5f));
	REQUIRE_FALSE(engine::Physics::Raycast({ 0.0f, 150.0f }, { 1.0f, 0.0f }, 1000.0f, hit)); // above the turned wall
}

TEST_CASE("a raycast is a line of sight for an NPC", "[US14][Maximum]")
{
	World world;
	engine::GameObject* npc = world.AddBox({ 0.0f, 0.0f }, 32.0f);
	engine::GameObject* player = world.AddBox({ 400.0f, 0.0f }, 32.0f);
	engine::GameObject* wall = world.AddWall({ 200.0f, 0.0f }, 20.0f, 100.0f);
	world.Step();

	const engine::Point from = npc->GetWorldPosition();
	const engine::Point toPlayer = player->GetWorldPosition() - from;

	engine::RaycastHit hit;
	REQUIRE(engine::Physics::Raycast(from, toPlayer, 500.0f, hit, engine::PhysicsLayer::All, npc));
	REQUIRE(hit.object == wall); // the wall is in the way: the NPC does not see the player

	world.scene.Destroy(wall);
	world.Step();
	REQUIRE(engine::Physics::Raycast(from, toPlayer, 500.0f, hit, engine::PhysicsLayer::All, npc));
	REQUIRE(hit.object == player); // the wall is gone: the NPC sees the player
}

TEST_CASE("a fast object does not tunnel through a thin wall", "[US14][Maximum]")
{
	// 6000 pixels per second is 100 pixels in one step. The wall is 2 pixels thick.
	for (bool isBullet : { false, true })
	{
		INFO("isBullet = " << isBullet);
		World world;
		world.AddWall({ 300.0f, 0.0f }, 2.0f, 400.0f);
		engine::GameObject* ball = world.AddBall({ 0.0f, 0.0f }, 4.0f);
		BodyOf(ball)->isBullet = isBullet;
		world.Step();
		BodyOf(ball)->SetVelocity({ 6000.0f, 0.0f });

		world.Step(60);

		REQUIRE(X(ball) < 300.0f);
	}
}

TEST_CASE("a fast object does not tunnel through a thin wall when it falls", "[US14][Maximum]")
{
	World world;
	world.AddWall({ 0.0f, 500.0f }, 400.0f, 2.0f);
	engine::GameObject* crate = world.AddBox({ 0.0f, 0.0f }, 16.0f);
	BodyOf(crate)->isBullet = true;
	world.Step();
	BodyOf(crate)->SetVelocity({ 0.0f, 9000.0f });

	world.Step(60);

	REQUIRE(Y(crate) < 500.0f);
}

TEST_CASE("bodies are created at the first update", "[US14][Minimum]")
{
	World world;
	world.AddBox({ 0.0f, 0.0f }, 32.0f);

	REQUIRE(world.physics.GetBodyCount() == 0); // bodies are made in OnStart, at the first update
	world.Step();
	REQUIRE(world.physics.GetBodyCount() == 1);
}
