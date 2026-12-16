#pragma once

#include <engine/components/BehaviourScript.h>
#include <engine/core/Point.h>

namespace engine
{
	class GameObject;
	class Rigidbody;
} // namespace engine

// Controls the player of the physics test field (US14): walking, jumping, dropping balls,
// moving the platform, a ray in front of the player and a message when the player enters the trigger zone.
class PhysicsDemoController : public engine::BehaviourScript
{
	public:
		void OnStart() override;
		void OnUpdate(float deltaTime) override;
		void OnEvent(const engine::Event& event) override;

	private:
		void DropBall();
		void MovePlatform();
		void DrawRay();

		engine::Rigidbody* m_body = nullptr;
		engine::GameObject* m_platform = nullptr;
		engine::GameObject* m_zone = nullptr;
		float m_platformSpeed = 80.0f;
		int m_ballCount = 0;
};
