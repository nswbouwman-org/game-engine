#include <memory>
#include <string>
#include <utility>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <engine/audio/Audio.h>
#include <engine/components/AudioSource.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>
#include <engine/world/SceneManager.h>

#include "facades/IAudioFacade.h"
#include "mocks/MockAudioFacade.h"
#include "mocks/SceneManagerTestAccess.h"
#include "mocks/ServiceLocatorGuard.h"

namespace
{

	class MusicScene : public engine::Scene
	{
		public:
			explicit MusicScene(std::string musicPath)
				: m_musicPath(std::move(musicPath))
			{
			}

			void OnLoad() override
			{
				SetMusic(m_musicPath);
				SetMusicVolume(0.5f);
			}

		private:
			std::string m_musicPath;
	};

} // namespace

TEST_CASE("every scene starts its own music", "[US12][Minimum]")
{
	test::MockAudioFacade audio;
	test::ServiceLocatorGuard<engine::IAudioFacade> guard(&audio);

	engine::SceneManager scenes;
	scenes.RegisterScene("Menu", [] { return std::make_unique<MusicScene>("assets/audio/menu.ogg"); });
	scenes.RegisterScene("Forest", [] { return std::make_unique<MusicScene>("assets/audio/forest.ogg"); });

	scenes.LoadScene("Menu");
	engine::SceneManagerTestAccess::EndFrame(scenes);
	REQUIRE(audio.currentMusic == "assets/audio/menu.ogg");
	REQUIRE(audio.currentMusicVolume == Catch::Approx(0.5f));

	scenes.LoadScene("Forest");
	engine::SceneManagerTestAccess::EndFrame(scenes);
	REQUIRE(audio.currentMusic == "assets/audio/forest.ogg");
}

TEST_CASE("music can be paused and resumed from game code", "[US12][Minimum]")
{
	test::MockAudioFacade audio;
	test::ServiceLocatorGuard<engine::IAudioFacade> guard(&audio);

	engine::Audio::PauseMusic();
	REQUIRE(audio.isMusicPaused);

	engine::Audio::ResumeMusic();
	REQUIRE_FALSE(audio.isMusicPaused);
}

TEST_CASE("music and effects have a separate volume", "[US12][Medium]")
{
	test::MockAudioFacade audio;
	test::ServiceLocatorGuard<engine::IAudioFacade> guard(&audio);

	engine::Audio::SetMusicVolume(0.3f);
	engine::Audio::SetEffectsVolume(0.8f);

	REQUIRE(engine::Audio::GetMusicVolume() == Catch::Approx(0.3f));
	REQUIRE(engine::Audio::GetEffectsVolume() == Catch::Approx(0.8f));
}

TEST_CASE("the crossfade duration can be set", "[US12][Medium]")
{
	test::MockAudioFacade audio;
	test::ServiceLocatorGuard<engine::IAudioFacade> guard(&audio);

	engine::Audio::SetCrossfadeDuration(2.5f);
	REQUIRE(engine::Audio::GetCrossfadeDuration() == Catch::Approx(2.5f));
}

TEST_CASE("an AudioSource plays its clip with its own volume", "[US12][Medium]")
{
	test::MockAudioFacade audio;
	test::ServiceLocatorGuard<engine::IAudioFacade> guard(&audio);

	engine::GameObject object;
	auto* source = object.AddComponent<engine::AudioSource>();
	source->clip = "assets/audio/slash.wav";
	source->volume = 0.4f;

	source->Play();
	source->Play();

	REQUIRE(audio.effects.size() == 2);
	REQUIRE(audio.effects[0] == "assets/audio/slash.wav");
	REQUIRE(audio.effectVolumes[0] == Catch::Approx(0.4f));
}

TEST_CASE("audio calls without an audio service do not crash", "[US12][Minimum]")
{
	engine::Audio::PauseMusic();
	engine::Audio::SetMusicVolume(0.5f);

	engine::GameObject object;
	auto* source = object.AddComponent<engine::AudioSource>();
	source->clip = "assets/audio/slash.wav";
	source->Play();

	REQUIRE(engine::Audio::GetMusicVolume() == Catch::Approx(0.0f));
}
