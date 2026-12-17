#include "scripts/PlayerController.h"

#include <algorithm>
#include <cmath>

#include <engine/components/Animator.h>
#include <engine/components/AudioSource.h>
#include <engine/components/BoxCollider.h>
#include <engine/components/Sprite.h>
#include <engine/events/AnimationEvent.h>
#include <engine/input/Input.h>
#include <engine/world/Camera.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>
#include <engine/world/Transform.h>

#include "levels/LevelBounds.h"

using engine::Input;
using engine::KeyCode;

namespace
{

	struct Aabb
	{
			float left = 0.0f;
			float top = 0.0f;
			float right = 0.0f;
			float bottom = 0.0f;
	};

	Aabb BoxAt(engine::Point center, const engine::BoxCollider& box)
	{
		const float halfWidth = box.width * 0.5f;
		const float halfHeight = box.height * 0.5f;
		const float x = center.x + box.offset.x;
		const float y = center.y + box.offset.y;
		return { x - halfWidth, y - halfHeight, x + halfWidth, y + halfHeight };
	}

	bool Overlaps(const Aabb& first, const Aabb& second)
	{
		return first.left < second.right && first.right > second.left && first.top < second.bottom && first.bottom > second.top;
	}

	bool HitsSolid(engine::Scene& scene, engine::GameObject& self, engine::Point position)
	{
		const engine::BoxCollider* body = self.GetComponent<engine::BoxCollider>();
		if (body == nullptr)
			return false;

		const Aabb player = BoxAt(position, *body);
		bool hit = false;
		scene.ForEachGameObject([&](engine::GameObject& other)
			{
				if (&other == &self || hit)
					return;
				const engine::BoxCollider* box = other.GetComponent<engine::BoxCollider>();
				if (box == nullptr || box->isTrigger)
					return;
				if (Overlaps(player, BoxAt(other.GetWorldPosition(), *box)))
					hit = true;
			});
		return hit;
	}

} // namespace

void PlayerController::OnStart()
{
	SubscribeTo(engine::EventType::AnimationFrame);
}

void PlayerController::OnEvent(const engine::Event& event)
{
	const auto* frame = dynamic_cast<const engine::AnimationEvent*>(&event);
	if (frame == nullptr || frame->source != GetGameObject())
		return;

	engine::AudioSource* audio = GetGameObject()->GetComponent<engine::AudioSource>();
	if (audio == nullptr)
		audio = GetGameObject()->AddComponent<engine::AudioSource>();

	if (frame->name == "Footstep")
		audio->clip = "assets/audio/footstep.wav";
	else if (frame->name == "Hit")
		audio->clip = "assets/audio/slash.wav";
	else
		return;

	audio->Play();
}

void PlayerController::OnUpdate(float deltaTime)
{
	engine::Point direction;
	if (Input::GetKey(KeyCode::Left) || Input::GetKey(KeyCode::A))
		direction.x -= 1.0f;
	if (Input::GetKey(KeyCode::Right) || Input::GetKey(KeyCode::D))
		direction.x += 1.0f;
	if (Input::GetKey(KeyCode::Up) || Input::GetKey(KeyCode::W))
		direction.y -= 1.0f; // y increases downward
	if (Input::GetKey(KeyCode::Down) || Input::GetKey(KeyCode::S))
		direction.y += 1.0f;

	// Opposite keys cancel. The remaining direction is normalized so a diagonal
	// covers the same distance per second as a straight line.
	const float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
	if (length > 0.0f)
	{
		direction.x /= length;
		direction.y /= length;
	}

	const bool sprintHeld = Input::GetKey(KeyCode::LShift) || Input::GetKey(KeyCode::RShift);
	const bool sprinting = sprintHeld && length > 0.0f && stamina > 0.0f;
	const float moveSpeed = speed * (sprinting ? sprintMultiplier : 1.0f);
	if (sprinting)
		stamina = std::max(0.0f, stamina - 28.0f * deltaTime);
	else if (!sprintHeld)
		stamina = std::min(maxStamina, stamina + 18.0f * deltaTime);

	engine::Scene* scene = GetScene();
	engine::GameObject* self = GetGameObject();
	engine::Point position = GetTransform().position;
	const engine::Point step = direction * (moveSpeed * deltaTime);

	position.x += step.x;
	if (scene != nullptr && HitsSolid(*scene, *self, position))
		position.x -= step.x;
	position.y += step.y;
	if (scene != nullptr && HitsSolid(*scene, *self, position))
		position.y -= step.y;

	position.x = std::clamp(position.x, LevelBounds::MinX, LevelBounds::MaxX);
	position.y = std::clamp(position.y, LevelBounds::MinY, LevelBounds::MaxY);
	GetTransform().position = position;

	// Keep the view inside the field. Near the border the player sits toward the edge of the screen.
	if (engine::Camera* camera = dynamic_cast<engine::Camera*>(scene != nullptr ? scene->FindByName("MainCamera") : nullptr))
	{
		if (camera->GetParent() == self)
		{
			const float cameraX = std::clamp(position.x, LevelBounds::ViewHalfX, LevelBounds::MapWidth - LevelBounds::ViewHalfX);
			const float cameraY = std::clamp(position.y, LevelBounds::ViewHalfY, LevelBounds::MapHeight - LevelBounds::ViewHalfY);
			camera->GetTransform().position = { cameraX - position.x, cameraY - position.y };
		}
	}

	if (engine::Animator* animator = self->GetComponent<engine::Animator>())
	{
		const float travelled = std::sqrt(direction.x * direction.x + direction.y * direction.y);
		animator->SetBool("moving", travelled > 0.0f);

		if (Input::GetKeyDown(KeyCode::Space))
			animator->SetBool("attack", true);
	}

	if (direction.x != 0.0f || direction.y != 0.0f)
	{
		if (std::abs(direction.x) > std::abs(direction.y))
			m_facingRow = direction.x > 0.0f ? 2 : 1; // row 1 is left, row 2 is right
		else
			m_facingRow = direction.y > 0.0f ? 0 : 3;
	}

	// The animator picks the frame. This chooses the facing row on the swordsman sheet.
	if (engine::Sprite* sprite = self->GetComponent<engine::Sprite>())
		sprite->sourceRect.y = m_facingRow * 64;
	// TODO(US09): SubscribeTo(EventType::AnimationFrame) and react to Footstep / Hit from player.json.
}
