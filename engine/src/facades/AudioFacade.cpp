#include "facades/AudioFacade.h"

#include <algorithm>

#include "engine/core/Logger.h"

namespace engine
{

	void AudioFacade::PlayEffect(const std::string& path)
	{
		// Remove finished sounds.
		m_sounds.remove_if([](const sf::Sound& sound) { return sound.getStatus() == sf::Sound::Status::Stopped; });

		const sf::SoundBuffer* buffer = GetBuffer(path);
		if (buffer == nullptr)
			return;

		m_sounds.emplace_back(*buffer).play();
	}

	void AudioFacade::PlayMusic(const std::string& path, float volume)
	{
		m_music.stop();
		if (!m_music.openFromFile(path))
		{
			Logger::LogError("Music not found: " + path);
			return;
		}
		m_music.setVolume(std::clamp(volume, 0.0f, 1.0f) * 100.0f);
		m_music.setLooping(true);
		m_music.play();
	}

	void AudioFacade::PauseMusic()
	{
		m_music.pause();
	}

	void AudioFacade::ResumeMusic()
	{
		if (m_music.getStatus() == sf::Music::Status::Paused)
			m_music.play();
	}

	void AudioFacade::StopMusic()
	{
		m_music.stop();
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

} // namespace engine