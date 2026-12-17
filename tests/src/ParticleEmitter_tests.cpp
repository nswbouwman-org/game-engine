#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <engine/components/ParticleEmitter.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>

#include "facades/IRenderFacade.h"
#include "mocks/MockRenderFacade.h"
#include "mocks/SceneTestAccess.h"
#include "mocks/ServiceLocatorGuard.h"

using engine::SceneTestAccess;

namespace
{

	class TestScene : public engine::Scene
	{
	};

	engine::ParticleEmitter* AddEmitter(engine::Scene& scene, engine::Point position = { 0.0f, 0.0f })
	{
		engine::GameObject* object = scene.CreateGameObject("Fx");
		object->GetTransform().position = position;
		engine::ParticleEmitter* emitter = object->AddComponent<engine::ParticleEmitter>();
		emitter->playOnStart = false;
		emitter->emissionRate = 0.0f;
		emitter->burstCount = 0;
		emitter->lifetime = 10.0f;
		emitter->lifetimeVariance = 0.0f;
		emitter->speed = 0.0f;
		emitter->speedVariance = 0.0f;
		emitter->spreadDegrees = 0.0f;
		emitter->gravity = { 0.0f, 0.0f };
		emitter->shape = engine::ParticleShape::Point;
		emitter->startSize = 4.0f;
		emitter->endSize = 4.0f;
		emitter->stretch = 1.0f;
		emitter->worldSpace = true;
		emitter->maxParticles = 256;
		emitter->looping = true;
		emitter->duration = 0.0f;
		emitter->seed = 1;
		return emitter;
	}

	engine::Point CenterOf(const test::DrawnRect& rect)
	{
		return { rect.position.x + rect.size.x * 0.5f, rect.position.y + rect.size.y * 0.5f };
	}

	void Render(engine::ParticleEmitter& emitter, test::MockRenderFacade& renderer)
	{
		test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);
		emitter.OnRender();
	}

} // namespace

TEST_CASE("Emit spawns that many particles and ignores a non-positive count", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);

	emitter->Emit(0);
	emitter->Emit(-4);
	REQUIRE(emitter->GetParticleCount() == 0);

	emitter->Emit(3);
	REQUIRE(emitter->GetParticleCount() == 3);
	REQUIRE_FALSE(emitter->IsPlaying());
}

TEST_CASE("a particle moves along its direction and a longer vector is not faster", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);
	emitter->direction = { 2.0f, 0.0f };
	emitter->speed = 40.0f;
	emitter->Emit(1);
	emitter->OnUpdate(0.5f);

	test::MockRenderFacade renderer;
	Render(*emitter, renderer);

	REQUIRE(renderer.rects.size() == 1);
	const engine::Point center = CenterOf(renderer.rects[0]);
	REQUIRE(center.x == Catch::Approx(20.0f));
	REQUIRE(center.y == Catch::Approx(0.0f));
}

TEST_CASE("a zero direction moves the particle up", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);
	emitter->direction = { 0.0f, 0.0f };
	emitter->speed = 40.0f;
	emitter->Emit(1);
	emitter->OnUpdate(0.5f);

	test::MockRenderFacade renderer;
	Render(*emitter, renderer);

	const engine::Point center = CenterOf(renderer.rects[0]);
	REQUIRE(center.x == Catch::Approx(0.0f));
	REQUIRE(center.y == Catch::Approx(-20.0f));
}

TEST_CASE("gravity is applied on top of the start speed", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);
	emitter->direction = { 1.0f, 0.0f };
	emitter->speed = 10.0f;
	emitter->gravity = { 0.0f, 10.0f };
	emitter->Emit(1);
	emitter->OnUpdate(1.0f);

	test::MockRenderFacade renderer;
	Render(*emitter, renderer);

	const engine::Point center = CenterOf(renderer.rects[0]);
	REQUIRE(center.x == Catch::Approx(10.0f));
	REQUIRE(center.y == Catch::Approx(10.0f));
}

TEST_CASE("a particle disappears when its lifetime has passed", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);
	emitter->lifetime = 1.0f;
	emitter->Emit(2);

	emitter->OnUpdate(0.5f);
	REQUIRE(emitter->GetParticleCount() == 2);

	emitter->OnUpdate(0.5f);
	REQUIRE(emitter->GetParticleCount() == 0);
}

TEST_CASE("Play emits over time and Stop keeps the particles that are already alive", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);
	emitter->emissionRate = 4.0f;
	emitter->looping = true;

	SceneTestAccess::Update(scene, 0.5f);
	REQUIRE(emitter->GetParticleCount() == 0);
	REQUIRE_FALSE(emitter->IsPlaying());

	emitter->Play();
	REQUIRE(emitter->IsPlaying());
	SceneTestAccess::Update(scene, 0.25f);
	REQUIRE(emitter->GetParticleCount() == 1);

	// 0.125 is exact in binary, so the leftover half particle is kept for the next frame.
	SceneTestAccess::Update(scene, 0.125f);
	REQUIRE(emitter->GetParticleCount() == 1);
	SceneTestAccess::Update(scene, 0.125f);
	REQUIRE(emitter->GetParticleCount() == 2);

	emitter->Stop();
	REQUIRE_FALSE(emitter->IsPlaying());
	SceneTestAccess::Update(scene, 0.5f);
	REQUIRE(emitter->GetParticleCount() == 2);
}

TEST_CASE("a non-looping emitter stops after its duration and a looping one does not", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* once = AddEmitter(scene);
	once->emissionRate = 4.0f;
	once->looping = false;
	once->duration = 0.25f;
	once->Play();
	once->OnUpdate(0.25f);
	REQUIRE(once->GetParticleCount() == 1);
	REQUIRE_FALSE(once->IsPlaying());
	once->OnUpdate(0.25f);
	REQUIRE(once->GetParticleCount() == 1);

	engine::ParticleEmitter* loop = AddEmitter(scene);
	loop->emissionRate = 4.0f;
	loop->looping = true;
	loop->duration = 0.25f;
	loop->Play();
	loop->OnUpdate(0.25f);
	loop->OnUpdate(0.25f);
	REQUIRE(loop->GetParticleCount() == 2);
	REQUIRE(loop->IsPlaying());
}

TEST_CASE("the oldest particle is replaced when the cap is reached", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);
	emitter->maxParticles = 1;
	emitter->direction = { 1.0f, 0.0f };
	emitter->speed = 100.0f;
	emitter->Emit(1);
	emitter->OnUpdate(1.0f);

	emitter->Emit(1);
	REQUIRE(emitter->GetParticleCount() == 1);

	test::MockRenderFacade renderer;
	Render(*emitter, renderer);
	REQUIRE(renderer.rects.size() == 1);
	REQUIRE(CenterOf(renderer.rects[0]).x == Catch::Approx(0.0f));
}

TEST_CASE("world space stays put and local space follows the object", "[US101]")
{
	TestScene scene;
	engine::GameObject* parent = scene.CreateGameObject("Parent");
	parent->GetTransform().position = { 100.0f, 0.0f };
	engine::GameObject* child = scene.CreateGameObject("Child");
	child->GetTransform().position = { 5.0f, 7.0f };
	child->SetParent(parent);

	engine::ParticleEmitter* world = child->AddComponent<engine::ParticleEmitter>();
	world->playOnStart = false;
	world->lifetime = 10.0f;
	world->lifetimeVariance = 0.0f;
	world->speed = 0.0f;
	world->speedVariance = 0.0f;
	world->spreadDegrees = 0.0f;
	world->gravity = { 0.0f, 0.0f };
	world->startSize = 4.0f;
	world->endSize = 4.0f;
	world->stretch = 1.0f;
	world->worldSpace = true;
	world->Emit(1);

	test::MockRenderFacade worldRenderer;
	Render(*world, worldRenderer);
	engine::Point center = CenterOf(worldRenderer.rects[0]);
	REQUIRE(center.x == Catch::Approx(105.0f));
	REQUIRE(center.y == Catch::Approx(7.0f));

	parent->GetTransform().position = { 0.0f, 0.0f };
	worldRenderer.rects.clear();
	Render(*world, worldRenderer);
	center = CenterOf(worldRenderer.rects[0]);
	REQUIRE(center.x == Catch::Approx(105.0f));
	REQUIRE(center.y == Catch::Approx(7.0f));

	engine::ParticleEmitter* local = AddEmitter(scene, { 10.0f, 20.0f });
	local->worldSpace = false;
	local->Emit(1);
	local->GetGameObject()->GetTransform().position = { 30.0f, 50.0f };

	test::MockRenderFacade localRenderer;
	Render(*local, localRenderer);
	center = CenterOf(localRenderer.rects[0]);
	REQUIRE(center.x == Catch::Approx(30.0f));
	REQUIRE(center.y == Catch::Approx(50.0f));
}

TEST_CASE("circle and box shapes spawn inside their area", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* circle = AddEmitter(scene);
	circle->shape = engine::ParticleShape::Circle;
	circle->shapeRadius = 40.0f;
	circle->seed = 1;
	circle->Emit(24);

	test::MockRenderFacade circleRenderer;
	Render(*circle, circleRenderer);
	REQUIRE(circleRenderer.rects.size() == 24);

	float minX = 1000.0f;
	float maxX = -1000.0f;
	for (const test::DrawnRect& rect : circleRenderer.rects)
	{
		const engine::Point center = CenterOf(rect);
		const float distanceSquared = center.x * center.x + center.y * center.y;
		REQUIRE(distanceSquared <= 40.0f * 40.0f + 0.01f);
		if (center.x < minX)
			minX = center.x;
		if (center.x > maxX)
			maxX = center.x;
	}
	REQUIRE(maxX - minX > 1.0f);

	engine::ParticleEmitter* box = AddEmitter(scene);
	box->shape = engine::ParticleShape::Box;
	box->shapeWidth = 80.0f;
	box->shapeHeight = 40.0f;
	box->seed = 2;
	box->Emit(24);

	test::MockRenderFacade boxRenderer;
	Render(*box, boxRenderer);
	float minY = 1000.0f;
	float maxY = -1000.0f;
	for (const test::DrawnRect& rect : boxRenderer.rects)
	{
		const engine::Point center = CenterOf(rect);
		REQUIRE(center.x >= -40.01f);
		REQUIRE(center.x <= 40.01f);
		REQUIRE(center.y >= -20.01f);
		REQUIRE(center.y <= 20.01f);
		if (center.y < minY)
			minY = center.y;
		if (center.y > maxY)
			maxY = center.y;
	}
	REQUIRE(maxY - minY > 1.0f);
}

TEST_CASE("a full spread sends particles different ways and a cone of zero does not", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* spread = AddEmitter(scene);
	spread->spreadDegrees = 360.0f;
	spread->speed = 100.0f;
	spread->direction = { 1.0f, 0.0f };
	spread->Emit(16);
	spread->OnUpdate(1.0f);

	test::MockRenderFacade spreadRenderer;
	Render(*spread, spreadRenderer);
	float minY = 1000.0f;
	float maxY = -1000.0f;
	for (const test::DrawnRect& rect : spreadRenderer.rects)
	{
		const float y = CenterOf(rect).y;
		if (y < minY)
			minY = y;
		if (y > maxY)
			maxY = y;
	}
	REQUIRE(maxY - minY > 1.0f);

	engine::ParticleEmitter* straight = AddEmitter(scene);
	straight->spreadDegrees = 0.0f;
	straight->speed = 50.0f;
	straight->direction = { 1.0f, 0.0f };
	straight->Emit(4);
	straight->OnUpdate(1.0f);

	test::MockRenderFacade straightRenderer;
	Render(*straight, straightRenderer);
	REQUIRE(straightRenderer.rects.size() == 4);
	for (const test::DrawnRect& rect : straightRenderer.rects)
	{
		const engine::Point center = CenterOf(rect);
		REQUIRE(center.x == Catch::Approx(50.0f));
		REQUIRE(center.y == Catch::Approx(0.0f));
	}
}

TEST_CASE("size and color fade from the start value toward the end value", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene, { 12.0f, 34.0f });
	emitter->lifetime = 2.0f;
	emitter->startSize = 10.0f;
	emitter->endSize = 20.0f;
	emitter->stretch = 3.0f;
	emitter->startColor = { 1.0f, 0.0f, 0.0f, 1.0f };
	emitter->endColor = { 0.0f, 0.0f, 1.0f, 0.0f };
	emitter->Emit(1);

	test::MockRenderFacade atBirth;
	Render(*emitter, atBirth);
	REQUIRE(atBirth.rects.size() == 1);
	REQUIRE(atBirth.rects[0].size.x == Catch::Approx(10.0f));
	REQUIRE(atBirth.rects[0].size.y == Catch::Approx(30.0f));
	REQUIRE(CenterOf(atBirth.rects[0]).x == Catch::Approx(12.0f));
	REQUIRE(CenterOf(atBirth.rects[0]).y == Catch::Approx(34.0f));
	REQUIRE(atBirth.rects[0].color.r == Catch::Approx(1.0f));
	REQUIRE(atBirth.rects[0].color.a == Catch::Approx(1.0f));

	emitter->OnUpdate(1.0f);
	test::MockRenderFacade halfway;
	Render(*emitter, halfway);
	REQUIRE(halfway.rects[0].size.x == Catch::Approx(15.0f));
	REQUIRE(halfway.rects[0].size.y == Catch::Approx(45.0f));
	REQUIRE(halfway.rects[0].color.r == Catch::Approx(0.5f));
	REQUIRE(halfway.rects[0].color.b == Catch::Approx(0.5f));
	REQUIRE(halfway.rects[0].color.a == Catch::Approx(0.5f));
}

TEST_CASE("values set in code make a particle rise and fade", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);
	emitter->direction = { 0.0f, -1.0f };
	emitter->speed = 20.0f;
	emitter->lifetime = 2.0f;
	emitter->startSize = 6.0f;
	emitter->endSize = 6.0f;
	emitter->startColor = { 1.0f, 1.0f, 1.0f, 1.0f };
	emitter->endColor = { 1.0f, 1.0f, 1.0f, 0.0f };
	emitter->Emit(1);
	emitter->OnUpdate(1.0f);

	test::MockRenderFacade renderer;
	Render(*emitter, renderer);
	REQUIRE(CenterOf(renderer.rects[0]).y == Catch::Approx(-20.0f));
	REQUIRE(renderer.rects[0].color.a == Catch::Approx(0.5f));
}

TEST_CASE("the scene draws one rectangle per living particle", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene, { 8.0f, 9.0f });
	emitter->lifetime = 1.0f;
	emitter->Emit(2);
	emitter->OnUpdate(1.0f);
	REQUIRE(emitter->GetParticleCount() == 0);

	test::MockRenderFacade dead;
	{
		test::ServiceLocatorGuard<engine::IRenderFacade> guard(&dead);
		SceneTestAccess::Render(scene);
	}
	REQUIRE(dead.rects.empty());

	emitter->lifetime = 10.0f;
	emitter->Emit(2);
	test::MockRenderFacade alive;
	{
		test::ServiceLocatorGuard<engine::IRenderFacade> guard(&alive);
		SceneTestAccess::Render(scene);
	}
	REQUIRE(alive.rects.size() == 2);
}

TEST_CASE("rendering without a renderer does not crash", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);
	emitter->Emit(1);
	emitter->OnRender();
	REQUIRE(emitter->GetParticleCount() == 1);
}

TEST_CASE("playOnStart emits on the first frame and an inactive emitter does not", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);
	emitter->playOnStart = true;
	emitter->emissionRate = 4.0f;
	emitter->looping = true;
	emitter->SetActive(false);

	SceneTestAccess::Update(scene, 0.5f);
	REQUIRE(emitter->GetParticleCount() == 0);

	emitter->SetActive(true);
	SceneTestAccess::Update(scene, 0.5f);
	REQUIRE(emitter->GetParticleCount() == 2);
	REQUIRE(emitter->IsPlaying());
}

TEST_CASE("Clear removes particles and leaves a playing emitter playing", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);
	emitter->emissionRate = 4.0f;
	emitter->Play();
	emitter->OnUpdate(0.25f);
	REQUIRE(emitter->GetParticleCount() == 1);

	emitter->Clear();
	REQUIRE(emitter->GetParticleCount() == 0);
	REQUIRE(emitter->IsPlaying());

	emitter->OnUpdate(0.25f);
	REQUIRE(emitter->GetParticleCount() == 1);
}

TEST_CASE("two emitters on different objects do not share particles", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* first = AddEmitter(scene);
	engine::ParticleEmitter* second = AddEmitter(scene, { 40.0f, 0.0f });
	first->Emit(2);
	REQUIRE(first->GetParticleCount() == 2);
	REQUIRE(second->GetParticleCount() == 0);
}

TEST_CASE("presets describe smoke, fire, an explosion and rain", "[US101]")
{
	TestScene scene;
	engine::ParticleEmitter* emitter = AddEmitter(scene);
	emitter->playOnStart = true;
	emitter->seed = 99;

	emitter->SetPreset(engine::ParticlePreset::Smoke);
	REQUIRE(emitter->playOnStart);
	REQUIRE(emitter->seed == 99);
	REQUIRE(emitter->emissionRate > 0.0f);
	REQUIRE(emitter->burstCount == 0);
	REQUIRE(emitter->looping);
	REQUIRE(emitter->direction.y < 0.0f);
	REQUIRE(emitter->endSize > emitter->startSize);
	REQUIRE(emitter->endColor.a < emitter->startColor.a);
	REQUIRE(emitter->gravity.y <= 0.0f);
	REQUIRE(emitter->shape == engine::ParticleShape::Point);

	emitter->SetPreset(engine::ParticlePreset::Fire);
	REQUIRE(emitter->looping);
	REQUIRE(emitter->direction.y < 0.0f);
	REQUIRE(emitter->endSize < emitter->startSize);
	REQUIRE(emitter->startColor.r > emitter->startColor.b);
	REQUIRE(emitter->endColor.a < emitter->startColor.a);
	REQUIRE(emitter->shape == engine::ParticleShape::Point);
	REQUIRE(emitter->seed == 99);

	emitter->SetPreset(engine::ParticlePreset::Explosion);
	REQUIRE(emitter->emissionRate == 0.0f);
	REQUIRE(emitter->burstCount > 0);
	REQUIRE_FALSE(emitter->looping);
	REQUIRE(emitter->duration == 0.0f);
	REQUIRE(emitter->spreadDegrees >= 360.0f);
	REQUIRE(emitter->gravity.y > 0.0f);
	REQUIRE(emitter->shape == engine::ParticleShape::Circle);
	const int burst = emitter->burstCount;
	emitter->Play();
	REQUIRE(emitter->GetParticleCount() == burst);
	REQUIRE_FALSE(emitter->IsPlaying());

	emitter->Clear();
	emitter->SetPreset(engine::ParticlePreset::Rain);
	REQUIRE(emitter->emissionRate > 0.0f);
	REQUIRE(emitter->looping);
	REQUIRE(emitter->direction.y > 0.0f);
	REQUIRE(emitter->shape == engine::ParticleShape::Box);
	REQUIRE(emitter->shapeWidth > 0.0f);
	REQUIRE(emitter->stretch > 1.0f);
	REQUIRE(emitter->startColor.b > emitter->startColor.r);
	REQUIRE(emitter->playOnStart);
	REQUIRE(emitter->seed == 99);
}
