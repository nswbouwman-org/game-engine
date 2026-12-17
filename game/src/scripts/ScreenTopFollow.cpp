#include "scripts/ScreenTopFollow.h"

#include <engine/components/ParticleEmitter.h>
#include <engine/world/Camera.h>
#include <engine/world/Scene.h>

namespace
{

	constexpr float LogicalWidth = 1280.0f;
	constexpr float LogicalHeight = 720.0f;

} // namespace

void ScreenTopFollow::OnUpdate(float /*deltaTime*/)
{
	engine::Camera* camera = GetScene()->GetMainCamera();
	if (camera == nullptr || camera->zoom <= 0.0f)
		return;

	const engine::Point center = camera->GetWorldPosition();
	const float halfHeight = LogicalHeight / (2.0f * camera->zoom);
	GetTransform().position = { center.x, center.y - halfHeight };

	if (engine::ParticleEmitter* drops = GetGameObject()->GetComponent<engine::ParticleEmitter>())
		drops->shapeWidth = LogicalWidth / camera->zoom + 48.0f;
}
