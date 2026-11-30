#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <engine/components/Component.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>

#include "mocks/SceneTestAccess.h"

using engine::SceneTestAccess;

namespace
{

	// How often the engine called a component. Lives outside the component,
	// so a test can still read it after the component has been cleaned up.
	struct Calls
	{
			int starts = 0;
			int updates = 0;
			int destroys = 0;
	};

	// A component that counts how often the engine calls it.
	class CountingComponent : public engine::Component
	{
		public:
			explicit CountingComponent(Calls& calls)
				: m_calls(calls)
			{
			}

			void OnStart() override { ++m_calls.starts; }

			void OnUpdate(float /*deltaTime*/) override { ++m_calls.updates; }

			void OnDestroy() override { ++m_calls.destroys; }

		private:
			Calls& m_calls;
	};

	// A second component type, to check that GetComponent looks for the right type.
	class MoveRight : public engine::Component
	{
		public:
			void OnUpdate(float deltaTime) override { GetTransform().position.x += 100.0f * deltaTime; }
	};

	class TestScene : public engine::Scene
	{
	};

} // namespace

// UT05.1
TEST_CASE("a new GameObject has a default Transform", "[US05][Minimum]")
{
	TestScene scene;
	engine::GameObject* object = scene.CreateGameObject("Object");

	const engine::Transform& transform = object->GetTransform();
	REQUIRE(transform.position.x == 0.0f);
	REQUIRE(transform.position.y == 0.0f);
	REQUIRE(transform.rotation == 0.0f);
	REQUIRE(transform.scale.x == 1.0f);
	REQUIRE(transform.scale.y == 1.0f);
}

// UT05.2
TEST_CASE("AddComponent attaches the component to its GameObject", "[US05][Minimum]")
{
	TestScene scene;
	engine::GameObject* object = scene.CreateGameObject("Object");

	Calls calls;
	auto* component = object->AddComponent<CountingComponent>(calls);

	REQUIRE(component != nullptr);
	REQUIRE(component->GetGameObject() == object);
	REQUIRE(object->GetComponent<CountingComponent>() == component);
}

// UT05.3
TEST_CASE("OnStart runs once and OnUpdate runs every frame", "[US05][Minimum]")
{
	TestScene scene;
	Calls calls;
	scene.CreateGameObject("Object")->AddComponent<CountingComponent>(calls);

	SceneTestAccess::Update(scene);
	SceneTestAccess::Update(scene);
	SceneTestAccess::Update(scene);

	REQUIRE(calls.starts == 1);
	REQUIRE(calls.updates == 3);
}

// UT05.4
TEST_CASE("objects with different components behave differently", "[US05][Minimum]")
{
	TestScene scene;
	engine::GameObject* moving = scene.CreateGameObject("Moving");
	engine::GameObject* still = scene.CreateGameObject("Still");
	moving->AddComponent<MoveRight>();

	SceneTestAccess::Update(scene, 0.5f);

	REQUIRE(moving->GetTransform().position.x == Catch::Approx(50.0f));
	REQUIRE(still->GetTransform().position.x == 0.0f);
}

// UT05.5
TEST_CASE("GetComponent returns nullptr when the type is not attached", "[US05][Medium]")
{
	TestScene scene;
	engine::GameObject* object = scene.CreateGameObject("Object");
	Calls calls;
	object->AddComponent<CountingComponent>(calls);

	REQUIRE(object->GetComponent<MoveRight>() == nullptr);
}

// UT05.6
TEST_CASE("RemoveComponent hides the component at once but destroys it at the end of the frame", "[US05][Medium]")
{
	TestScene scene;
	engine::GameObject* object = scene.CreateGameObject("Object");
	Calls calls;
	object->AddComponent<CountingComponent>(calls);
	SceneTestAccess::Update(scene);

	object->RemoveComponent<CountingComponent>();

	// During the frame: no longer found and no longer updated, but not destroyed yet.
	REQUIRE(object->GetComponent<CountingComponent>() == nullptr);
	SceneTestAccess::Update(scene);
	REQUIRE(calls.updates == 1);
	REQUIRE(calls.destroys == 0);

	// End of the frame: now OnDestroy runs.
	SceneTestAccess::EndFrame(scene);
	REQUIRE(calls.destroys == 1);
}

// UT05.7
TEST_CASE("RemoveComponent of a type that is not attached does nothing", "[US05][Medium]")
{
	TestScene scene;
	engine::GameObject* object = scene.CreateGameObject("Object");
	Calls calls;
	auto* component = object->AddComponent<CountingComponent>(calls);

	object->RemoveComponent<MoveRight>();
	SceneTestAccess::EndFrame(scene);

	REQUIRE(object->GetComponent<CountingComponent>() == component);
}

// UT05.8
TEST_CASE("Destroy keeps the object until the end of the frame", "[US05][Medium]")
{
	TestScene scene;
	engine::GameObject* parent = scene.CreateGameObject("Parent");
	engine::GameObject* child = scene.CreateGameObject("Child");
	scene.CreateGameObject("Other");
	child->SetParent(parent);

	scene.Destroy(parent);

	// During the frame: still there, but FindByName no longer finds it.
	REQUIRE(scene.GetObjectCount() == 3);
	REQUIRE(scene.FindByName("Parent") == nullptr);

	// End of the frame: parent and child are gone, the other object stays.
	SceneTestAccess::EndFrame(scene);
	REQUIRE(scene.GetObjectCount() == 1);
	REQUIRE(scene.FindByName("Other") != nullptr);
}
