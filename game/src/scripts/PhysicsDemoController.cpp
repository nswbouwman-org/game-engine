#include "scripts/PhysicsDemoController.h"

#include <cmath>

#include <engine/components/CircleCollider.h>
#include <engine/components/Rigidbody.h>
#include <engine/core/Color.h>
#include <engine/core/DebugDraw.h>
#include <engine/core/Logger.h>
#include <engine/events/CollisionEvent.h>
#include <engine/input/Input.h>
#include <engine/input/KeyCode.h>
#include <engine/physics/Physics.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>

namespace
{

	constexpr float WalkSpeed = 260.0f; // pixels per second
	constexpr float JumpSpeed = 480.0f; // pixels per second, upward
	constexpr float RayLength = 700.0f;
	constexpr float PlatformLeft = 720.0f;
	constexpr float PlatformRight = 1000.0f;

} // namespace

void PhysicsDemoController::OnStart()
{
	m_body = GetGameObject()->GetComponent<engine::Rigidbody>();
	m_platform = GetScene()->FindByName("Platform");
	m_zone = GetScene()->FindByName("Zone");

	// US14: physics tells us about the start and end of a collision through an event.
	SubscribeTo(engine::EventType::Collision);

	if (engine::Rigidbody* platformBody =
			m_platform != nullptr ? m_platform->GetComponent<engine::Rigidbody>() : nullptr)
		platformBody->SetVelocity({ m_platformSpeed, 0.0f });
}

void PhysicsDemoController::OnUpdate(float /*deltaTime*/)
{
	if (m_body == nullptr)
		return;

	// Walking: set the horizontal speed, gravity keeps handling the vertical speed.
	engine::Point velocity = m_body->GetVelocity();
	velocity.x = 0.0f;
	if (engine::Input::GetKey(engine::KeyCode::Left))
		velocity.x -= WalkSpeed;
	if (engine::Input::GetKey(engine::KeyCode::Right))
		velocity.x += WalkSpeed;

	// Jumping: only when the player is hardly moving up or down, so on the ground (or on a crate).
	if (engine::Input::GetKeyDown(engine::KeyCode::Space) && std::abs(velocity.y) < 10.0f)
		velocity.y = -JumpSpeed;
	m_body->SetVelocity(velocity);

	if (engine::Input::GetKeyDown(engine::KeyCode::B))
		DropBall();

	MovePlatform();
	DrawRay();
}

void PhysicsDemoController::OnEvent(const engine::Event& event)
{
	if (event.GetType() != engine::EventType::Collision)
		return;

	const auto& collision = static_cast<const engine::CollisionEvent&>(event);

	// Every script gets every collision of the scene: look for our own pair.
	const bool isAboutZone = collision.isTrigger && collision.a == m_zone && collision.b == GetGameObject();
	if (!isAboutZone)
		return;

	if (collision.phase == engine::CollisionEvent::Phase::Enter)
		engine::Logger::Log("Player entered the trigger zone");
	else
		engine::Logger::Log("Player left the trigger zone");
}

void PhysicsDemoController::DropBall()
{
	engine::Scene* scene = GetScene();
	const float column = static_cast<float>(m_ballCount % 8);
	++m_ballCount;

	engine::GameObject* ball = scene->CreateGameObject("Ball");
	ball->GetTransform().position = { 200.0f + column * 90.0f, 60.0f };
	auto* collider = ball->AddComponent<engine::CircleCollider>();
	collider->radius = 14.0f;
	collider->restitution = 0.8f; // bounces
	auto* body = ball->AddComponent<engine::Rigidbody>();
	body->mass = 0.5f;
}

void PhysicsDemoController::MovePlatform()
{
	if (m_platform == nullptr)
		return;
	engine::Rigidbody* body = m_platform->GetComponent<engine::Rigidbody>();
	if (body == nullptr)
		return;

	// Turn around at both ends. A kinematic body keeps its speed until we change it.
	const float x = m_platform->GetWorldPosition().x;
	if (x > PlatformRight)
		m_platformSpeed = -std::abs(m_platformSpeed);
	else if (x < PlatformLeft)
		m_platformSpeed = std::abs(m_platformSpeed);
	body->SetVelocity({ m_platformSpeed, 0.0f });
}

void PhysicsDemoController::DrawRay()
{
	// A ray to the right, like the sight of an NPC (US14 Maximum). Green when nothing is in the way, red at a hit.
	const engine::Point origin = GetGameObject()->GetWorldPosition();
	engine::RaycastHit hit;
	const bool didHit = engine::Physics::Raycast(
		origin, { 1.0f, 0.0f }, RayLength, hit, engine::PhysicsLayer::All, GetGameObject()); // ignore the player itself

	if (didHit)
		engine::DebugDraw::DrawLine(origin, hit.point, engine::Color{ 1.0f, 0.3f, 0.3f, 1.0f });
	else
		engine::DebugDraw::DrawLine(
			origin, origin + engine::Point{ RayLength, 0.0f }, engine::Color{ 0.3f, 1.0f, 0.3f, 1.0f });
}
