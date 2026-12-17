#include "engine/components/AudioSource.h"

#include "facades/IAudioFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	void AudioSource::Play()
	{
		if (IAudioFacade* audio = ServiceLocator::Get<IAudioFacade>())
			audio->PlayEffect(clip, volume);
	}

} // namespace engine
