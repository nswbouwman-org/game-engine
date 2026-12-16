#include "engine/audio/Audio.h"

#include "facades/IAudioFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	// Audio is a thin layer for game developers over the internal IAudioFacade, like Input over IInputFacade.

	void Audio::PlayMusic(const std::string& path, float volume)
	{
		if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
			audio->PlayMusic(path, volume);
	}

	void Audio::PauseMusic()
	{
		if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
			audio->PauseMusic();
	}

	void Audio::ResumeMusic()
	{
		if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
			audio->ResumeMusic();
	}

	void Audio::StopMusic()
	{
		if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
			audio->StopMusic();
	}

	void Audio::SetMusicVolume(float volume)
	{
		if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
			audio->SetMusicVolume(volume);
	}

	float Audio::GetMusicVolume()
	{
		const IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>();
		return audio != nullptr ? audio->GetMusicVolume() : 0.0f;
	}

	void Audio::SetEffectsVolume(float volume)
	{
		if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
			audio->SetEffectsVolume(volume);
	}

	float Audio::GetEffectsVolume()
	{
		const IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>();
		return audio != nullptr ? audio->GetEffectsVolume() : 0.0f;
	}

	void Audio::SetCrossfadeDuration(float seconds)
	{
		if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
			audio->SetCrossfadeDuration(seconds);
	}

	float Audio::GetCrossfadeDuration()
	{
		const IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>();
		return audio != nullptr ? audio->GetCrossfadeDuration() : 0.0f;
	}

} // namespace engine
