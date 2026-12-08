#include "scenes/JumpscareScene.h"

#include <engine/components/AudioSource.h>
#include <engine/input/Input.h>
#include <engine/ui/Image.h>

namespace
{

	struct Scare
	{
			const char* path;
			float width;
			float height;
	};

	constexpr Scare Pictures[] = {
		{ "assets/sprites/ui/jumpscare_1.png", 720.0f, 507.0f },
		{ "assets/sprites/ui/jumpscare_2.png", 736.0f, 552.0f },
		{ "assets/sprites/ui/jumpscare_3.png", 736.0f, 615.0f },
	};

	constexpr float HoldSeconds = 0.42f;

} // namespace

void JumpscareScene::OnLoad()
{
	SetBackground({ 0.0f, 0.0f, 0.0f, 1.0f });

	auto* picture = CreateGameObject<engine::Image>("Jumpscare");
	picture->coverWindow = true;
	picture->texturePath = Pictures[0].path;
	picture->textureSize = { Pictures[0].width, Pictures[0].height };
	m_shown = 0;
}

void JumpscareScene::OnStart()
{
	auto* audio = CreateGameObject("JumpscareSound")->AddComponent<engine::AudioSource>();
	audio->clip = "assets/audio/jumpscare.wav";
	audio->Play();
}

void JumpscareScene::OnUpdate(float deltaTime)
{
	m_time += deltaTime;
	const int index = static_cast<int>(m_time / HoldSeconds);
	if (index >= 3)
	{
		engine::Input::RequestQuit();
		return;
	}

	if (index == m_shown)
		return;

	m_shown = index;
	if (auto* picture = dynamic_cast<engine::Image*>(FindByName("Jumpscare")))
	{
		picture->texturePath = Pictures[index].path;
		picture->textureSize = { Pictures[index].width, Pictures[index].height };
	}
}
