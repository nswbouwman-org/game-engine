#pragma once

#include <vector>

#include <engine/components/AudioSource.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>

// The controls that used to sit in the corner of a level. Pushed from the main menu and from pause.
// The arrows change the music and sound volume (US12).
class SettingsScene : public engine::Scene
{
	public:
		void OnLoad() override;
		void OnUpdate(float deltaTime) override;

	private:
		void ChangeMusicVolume(float change);
		void ChangeEffectsVolume(float change);
		void ShowVolumes();

		std::vector<engine::GameObject*> m_volumeText; // the percentages, rebuilt after every change
		engine::AudioSource* m_preview = nullptr;      // plays a sound so you hear the new effects volume
};
