#include <chrono>
#include <thread>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <engine/core/Clock.h>

namespace
{

	void SleepAtLeast(std::chrono::milliseconds duration)
	{
		const auto start = std::chrono::steady_clock::now();
		while (std::chrono::steady_clock::now() - start < duration)
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
	}

}

TEST_CASE("time scale starts at 1x")
{
	const engine::Clock clock;
	REQUIRE(clock.GetTimeScale() == 1.0f);
	REQUIRE_FALSE(clock.IsPaused());
}

TEST_CASE("faster and slower stop at 4x and 0.25x")
{
	engine::Clock clock;

	clock.SetTimeScale(clock.GetTimeScale() * 2.0f);
	REQUIRE(clock.GetTimeScale() == 2.0f);
	clock.SetTimeScale(clock.GetTimeScale() * 2.0f);
	REQUIRE(clock.GetTimeScale() == 4.0f);
	clock.SetTimeScale(clock.GetTimeScale() * 2.0f);
	REQUIRE(clock.GetTimeScale() == 4.0f);

	clock.SetTimeScale(clock.GetTimeScale() / 2.0f);
	REQUIRE(clock.GetTimeScale() == 2.0f);
	clock.SetTimeScale(0.1f);
	REQUIRE(clock.GetTimeScale() == 0.25f);
	clock.SetTimeScale(-1.0f);
	REQUIRE(clock.GetTimeScale() == 0.25f);
}

TEST_CASE("Home resets speed to 1x")
{
	engine::Clock clock;
	clock.SetTimeScale(4.0f);
	clock.SetTimeScale(1.0f);
	REQUIRE(clock.GetTimeScale() == 1.0f);
}

TEST_CASE("time scale limits are configurable")
{
	engine::Clock clock;
	clock.SetTimeScaleLimits(0.5f, 2.0f);

	clock.SetTimeScale(4.0f);
	REQUIRE(clock.GetTimeScale() == 2.0f);
	clock.SetTimeScale(0.1f);
	REQUIRE(clock.GetTimeScale() == 0.5f);

	clock.SetTimeScaleLimits(0.0f, 8.0f);
	clock.SetTimeScale(0.001f);
	REQUIRE(clock.GetTimeScale() == 0.01f);
	clock.SetTimeScale(8.0f);
	REQUIRE(clock.GetTimeScale() == 8.0f);

	clock.SetTimeScaleLimits(2.0f, 0.5f);
	clock.SetTimeScale(1.0f);
	REQUIRE(clock.GetTimeScale() == 2.0f);
}

TEST_CASE("narrower limits clamp the current scale")
{
	engine::Clock clock;
	clock.SetTimeScale(4.0f);
	clock.SetTimeScaleLimits(0.5f, 2.0f);
	REQUIRE(clock.GetTimeScale() == 2.0f);
}

TEST_CASE("scaled time follows the time scale, unscaled time does not")
{
	engine::Clock clock;
	clock.Tick();
	SleepAtLeast(std::chrono::milliseconds(40));
	clock.Tick();

	const float unscaled = clock.GetUnscaledDeltaTime();
	REQUIRE(unscaled >= 0.04f);
	REQUIRE(unscaled < 0.25f);

	clock.SetTimeScale(2.0f);
	REQUIRE(clock.GetDeltaTime() == Catch::Approx(unscaled * 2.0f));
	clock.SetTimeScale(0.25f);
	REQUIRE(clock.GetDeltaTime() == Catch::Approx(unscaled * 0.25f));

	REQUIRE(clock.GetUnscaledDeltaTime() == unscaled);
}

TEST_CASE("elapsed time stays unscaled")
{
	engine::Clock clock;
	clock.SetTimeScale(4.0f);
	clock.Tick();
	SleepAtLeast(std::chrono::milliseconds(40));
	clock.Tick();

	REQUIRE(clock.GetTime() == Catch::Approx(clock.GetUnscaledDeltaTime()));
}

TEST_CASE("a slow frame does not jump further than 0.25 seconds")
{
	engine::Clock clock;
	clock.Tick();
	SleepAtLeast(std::chrono::milliseconds(300));
	clock.Tick();

	REQUIRE(clock.GetUnscaledDeltaTime() == 0.25f);
	REQUIRE(clock.GetDeltaTime() == 0.25f);
}

TEST_CASE("the first tick produces no delta")
{
	engine::Clock clock;
	clock.Tick();
	REQUIRE(clock.GetDeltaTime() == 0.0f);
	REQUIRE(clock.GetUnscaledDeltaTime() == 0.0f);
	REQUIRE(clock.GetTime() == 0.0f);
}

TEST_CASE("pause stops delta without changing the scale")
{
	engine::Clock clock;
	clock.SetTimeScale(2.0f);
	clock.Tick();
	SleepAtLeast(std::chrono::milliseconds(40));
	clock.Tick();

	clock.SetPaused(true);
	SleepAtLeast(std::chrono::milliseconds(200));
	clock.Tick();

	REQUIRE(clock.IsPaused());
	REQUIRE(clock.GetDeltaTime() == 0.0f);
	REQUIRE(clock.GetTimeScale() == 2.0f);
	REQUIRE(clock.GetUnscaledDeltaTime() <= 0.25f);
	REQUIRE(clock.GetUnscaledDeltaTime() >= 0.04f);
}

TEST_CASE("resume continues at the same scale")
{
	engine::Clock clock;
	clock.SetTimeScale(2.0f);
	clock.Tick();
	clock.SetPaused(true);
	SleepAtLeast(std::chrono::milliseconds(40));
	clock.Tick();

	const float unscaled = clock.GetUnscaledDeltaTime();
	clock.SetPaused(false);

	REQUIRE(clock.GetTimeScale() == 2.0f);
	REQUIRE(clock.GetDeltaTime() == Catch::Approx(unscaled * 2.0f));
}
