#pragma once

#include <engine/components/BehaviourScript.h>

// Testobject voor de gameplay-snelheid (US06).
class SpeedTestMover : public engine::BehaviourScript
{
	public:
		void OnUpdate(float deltaTime) override;

		float speed = 300.0f;
		float rotationSpeed = 180.0f;
		float minX = 200.0f;
		float maxX = 1080.0f;

	private:
		float m_direction = 1.0f;
};
