#include "facades/AudioFacade.h"

#include <algorithm>

#include "engine/core/Logger.h"

namespace engine
{

	void AudioFacade::PlayEffect(const std::string& path, float volume)
	{
		// Remove finished sounds.
		m_sounds.remove_if([](const sf::Sound& sound) { return sound.getStatus() == sf::Sound::Status::Stopped; });

		const sf::SoundBuffer* buffer = GetBuffer(path);
		if (buffer == nullptr)
			return;

		sf::Sound& sound = m_sounds.emplace_back(*buffer);
		sound.setVolume(std::clamp(volume, 0.0f, 1.0f) * m_effectsVolume * 100.0f);
		sound.play();
	}

	void AudioFacade::PlayMusic(const std::string& path, float volume)
	{
		MusicChannel& current = m_channels[m_current];

		// The same track keeps playing, for example when a level restarts. It only fades back in.
		if (current.path == path && IsPlaying(current))
		{
			current.trackVolume = std::clamp(volume, 0.0f, 1.0f);
			current.fadeTarget = 1.0f;
			ResumeMusic();
			ApplyVolume(current);
			return;
		}

		MusicChannel& next = m_channels[1 - m_current];
		next.music.stop();
		if (!next.music.openFromFile(path))
		{
			Logger::LogError("Music not found: " + path);
			return;
		}

		// Crossfade: the old track fades out in Update, the new one fades in at the same time.
		current.fadeTarget = 0.0f;
		if (m_crossfadeDuration <= 0.0f || current.music.getStatus() == sf::Music::Status::Paused)
			current.music.stop();

		next.path = path;
		next.trackVolume = std::clamp(volume, 0.0f, 1.0f);
		next.fade = m_crossfadeDuration > 0.0f ? 0.0f : 1.0f;
		next.fadeTarget = 1.0f;
		next.music.setLooping(true);
		ApplyVolume(next);
		next.music.play();

		m_current = 1 - m_current;
	}

	void AudioFacade::PauseMusic()
	{
		for (MusicChannel& channel : m_channels)
		{
			if (channel.music.getStatus() == sf::Music::Status::Playing)
				channel.music.pause();
		}
	}

	void AudioFacade::ResumeMusic()
	{
		for (MusicChannel& channel : m_channels)
		{
			if (channel.music.getStatus() == sf::Music::Status::Paused)
				channel.music.play();
		}
	}

	void AudioFacade::StopMusic()
	{
		// Fades out in Update. Paused music stops at once, because a fade would not be heard.
		for (MusicChannel& channel : m_channels)
		{
			channel.fadeTarget = 0.0f;
			if (m_crossfadeDuration <= 0.0f || channel.music.getStatus() == sf::Music::Status::Paused)
				channel.music.stop();
		}
	}

	void AudioFacade::SetMusicVolume(float volume)
	{
		m_musicVolume = std::clamp(volume, 0.0f, 1.0f);
		for (MusicChannel& channel : m_channels)
			ApplyVolume(channel);
	}

	float AudioFacade::GetMusicVolume() const
	{
		return m_musicVolume;
	}

	void AudioFacade::SetEffectsVolume(float volume)
	{
		// Applies to the next effects. An effect that is already playing is short and keeps its volume.
		m_effectsVolume = std::clamp(volume, 0.0f, 1.0f);
	}

	float AudioFacade::GetEffectsVolume() const
	{
		return m_effectsVolume;
	}

	void AudioFacade::SetCrossfadeDuration(float seconds)
	{
		m_crossfadeDuration = std::max(0.0f, seconds);
	}

	float AudioFacade::GetCrossfadeDuration() const
	{
		return m_crossfadeDuration;
	}

	void AudioFacade::Update(float unscaledDeltaTime)
	{
		// Each frame the fade moves a step toward its target: 0 to 1 takes exactly the crossfade duration.
		const float step = m_crossfadeDuration > 0.0f ? unscaledDeltaTime / m_crossfadeDuration : 1.0f;

		for (MusicChannel& channel : m_channels)
		{
			if (channel.music.getStatus() != sf::Music::Status::Playing)
				continue; // stopped, or paused: a paused fade continues after ResumeMusic

			if (channel.fade < channel.fadeTarget)
				channel.fade = std::min(channel.fadeTarget, channel.fade + step);
			else
				channel.fade = std::max(channel.fadeTarget, channel.fade - step);
			ApplyVolume(channel);

			if (channel.fade <= 0.0f && channel.fadeTarget <= 0.0f)
				channel.music.stop(); // faded out
		}
	}

	const sf::SoundBuffer* AudioFacade::GetBuffer(const std::string& path)
	{
		if (auto found = m_buffers.find(path); found != m_buffers.end())
			return &found->second;

		sf::SoundBuffer buffer;
		if (!buffer.loadFromFile(path))
		{
			Logger::LogError("Sound not found: " + path);
			return nullptr;
		}

		auto inserted = m_buffers.emplace(path, std::move(buffer));
		return &inserted.first->second;
	}

	void AudioFacade::ApplyVolume(MusicChannel& channel)
	{
		channel.music.setVolume(channel.fade * channel.trackVolume * m_musicVolume * 100.0f);
	}

	bool AudioFacade::IsPlaying(const MusicChannel& channel) const
	{
		return channel.music.getStatus() != sf::Music::Status::Stopped;
	}

} // namespace engine
