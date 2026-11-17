#include "Rotator.h"
#include <cmath>

void Rotator::OnUpdate(float deltaTime)
{
	GetTransform().rotation = std::fmod(GetTransform().rotation + speed * deltaTime, 360.0f);
}
