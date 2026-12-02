#include <algorithm>
#include <cstddef>
#include <vector>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <engine/world/Scene.h>

#include "debug/FpsCounter.h"
#include "facades/IRenderFacade.h"
#include "mocks/MockRenderFacade.h"
#include "mocks/SceneTestAccess.h"
#include "mocks/ServiceLocatorGuard.h"

using engine::FpsCounter;
using engine::SceneTestAccess;

namespace
{

	// Frame times that a float can hold exactly, so the tests do not depend on rounding:
	// 1/16 s = 62.5 ms (16 FPS), 1/8 s = 125 ms (8 FPS) and 1/64 s = 15.625 ms (64 FPS).
	constexpr float SixteenthSecond = 0.0625f;
	constexpr float EighthSecond = 0.125f;
	constexpr float SixtyFourthSecond = 0.015625f;

	// Plays a number of frames of the same length.
	void Feed(FpsCounter& counter, int frameCount, float deltaTime, std::size_t objectCount = 0)
	{
		for (int i = 0; i < frameCount; ++i)
			counter.Update(deltaTime, objectCount);
	}

	// The rectangles of the overlay: the first one is the panel behind it, the others are the bars of the graph.
	std::vector<test::DrawnRect> BarsOf(const test::MockRenderFacade& renderer)
	{
		return std::vector<test::DrawnRect>(renderer.rects.begin() + 1, renderer.rects.end());
	}

	class TestScene : public engine::Scene
	{
	};

} // namespace

// UT04.1
TEST_CASE("the overlay is hidden until the hotkey toggles it", "[US04][Minimum]")
{
	FpsCounter counter;
	REQUIRE_FALSE(counter.IsVisible());

	counter.Toggle();
	REQUIRE(counter.IsVisible());

	counter.Toggle();
	REQUIRE_FALSE(counter.IsVisible());
}

// UT04.2
TEST_CASE("a hidden overlay draws nothing", "[US04][Minimum]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	Feed(counter, 8, SixteenthSecond, 10);
	counter.Render();

	REQUIRE(renderer.rects.empty());
	REQUIRE(renderer.texts.empty());
}

// UT04.3
TEST_CASE("the overlay is drawn in the top-right corner", "[US04][Minimum]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	counter.Toggle();
	Feed(counter, 8, SixteenthSecond);
	counter.Render();

	REQUIRE_FALSE(renderer.rects.empty());
	const test::DrawnRect panel = renderer.rects[0];
	REQUIRE(panel.position.x + panel.size.x <= 1280.0f);
	REQUIRE(panel.position.x > 1280.0f / 2.0f);
	REQUIRE(panel.position.y < 20.0f);
}

// UT04.4
TEST_CASE("the overlay stays in the top-right corner when the window size changes", "[US04][Minimum]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	counter.Toggle();

	renderer.windowSize = { 1280.0f, 720.0f };
	counter.Render();
	const test::DrawnRect small = renderer.rects[0];

	renderer.rects.clear();
	renderer.windowSize = { 1920.0f, 1080.0f };
	counter.Render();
	const test::DrawnRect large = renderer.rects[0];

	// The distance to the right edge and to the top stays the same.
	REQUIRE(
		(1920.0f - (large.position.x + large.size.x)) == Catch::Approx(1280.0f - (small.position.x + small.size.x)));
	REQUIRE(large.position.y == Catch::Approx(small.position.y));
}

// UT04.5
TEST_CASE("the FPS is refreshed every 0.5 seconds", "[US04][Minimum]")
{
	FpsCounter counter;

	// 7 frames of 1/16 s is 0.4375 s: not yet.
	Feed(counter, 7, SixteenthSecond);
	REQUIRE(counter.GetShownFps() == 0.0f);

	// The 8th frame completes 0.5 s: 8 frames in 0.5 s is 16 FPS.
	Feed(counter, 1, SixteenthSecond);
	REQUIRE(counter.GetShownFps() == Catch::Approx(16.0f));
}

// UT04.6
TEST_CASE("the shown FPS does not change between two refreshes", "[US04][Minimum]")
{
	FpsCounter counter;
	Feed(counter, 8, SixteenthSecond);
	REQUIRE(counter.GetShownFps() == Catch::Approx(16.0f));

	// Frames of 1/8 s: after 3 of them (0.375 s) the old value is still shown.
	Feed(counter, 3, EighthSecond);
	REQUIRE(counter.GetShownFps() == Catch::Approx(16.0f));

	// The 4th frame completes the next 0.5 s: 4 frames in 0.5 s is 8 FPS.
	Feed(counter, 1, EighthSecond);
	REQUIRE(counter.GetShownFps() == Catch::Approx(8.0f));
}

// UT04.7
TEST_CASE("the FPS is counted over the whole interval, also with frames of different length", "[US04][Minimum]")
{
	FpsCounter counter;

	// Two frames (0.125 s and 0.375 s) fill the 0.5 s: 2 frames in 0.5 s is 4 FPS.
	counter.Update(EighthSecond, 0);
	counter.Update(0.375f, 0);

	REQUIRE(counter.GetShownFps() == Catch::Approx(4.0f));
}

// UT04.8
TEST_CASE("before the first refresh there are no numbers to show", "[US04][Minimum]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	counter.Toggle();
	Feed(counter, 3, SixteenthSecond);
	counter.Render();

	REQUIRE(renderer.texts.size() == 3);
	REQUIRE(renderer.texts[0] == "FPS: --");
	REQUIRE(renderer.texts[1] == "Frame: -- ms");
}

// UT04.9
TEST_CASE("the overlay shows FPS, frame time and the number of GameObjects", "[US04][Medium]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	counter.Toggle();
	Feed(counter, 8, SixteenthSecond, 42);
	counter.Render();

	REQUIRE(renderer.texts.size() == 3);
	REQUIRE(renderer.texts[0] == "FPS: 16");
	REQUIRE(renderer.texts[1] == "Frame: 62.5 ms");
	REQUIRE(renderer.texts[2] == "Objects: 42");
}

// UT04.10
TEST_CASE("the frame time is the average of the interval", "[US04][Medium]")
{
	FpsCounter counter;

	// 0.125 s and 0.375 s: on average 250 ms per frame.
	counter.Update(EighthSecond, 0);
	counter.Update(0.375f, 0);

	REQUIRE(counter.GetShownFrameTimeMs() == Catch::Approx(250.0f));
}

// UT04.11
TEST_CASE("the number of GameObjects is refreshed together with the FPS", "[US04][Medium]")
{
	FpsCounter counter;
	REQUIRE(counter.GetShownObjectCount() == 0);

	// Still the old count while the interval has not ended.
	Feed(counter, 7, SixteenthSecond, 5);
	REQUIRE(counter.GetShownObjectCount() == 0);

	Feed(counter, 1, SixteenthSecond, 5);
	REQUIRE(counter.GetShownObjectCount() == 5);

	// The scene gets bigger: the next refresh shows it.
	Feed(counter, 8, SixteenthSecond, 9);
	REQUIRE(counter.GetShownObjectCount() == 9);
}

// UT04.12
TEST_CASE("an empty scene shows zero GameObjects", "[US04][Medium]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	counter.Toggle();
	Feed(counter, 8, SixteenthSecond, 0);
	counter.Render();

	REQUIRE(renderer.texts[2] == "Objects: 0");
}

// UT04.13
TEST_CASE("the scene counts only active GameObjects", "[US04][Medium]")
{
	TestScene scene;
	scene.CreateGameObject("Active");
	scene.CreateGameObject("AlsoActive");
	scene.CreateGameObject("Inactive")->active = false;

	// A child is not active when its parent is not, even if the child itself is.
	engine::GameObject* parent = scene.CreateGameObject("InactiveParent");
	parent->active = false;
	scene.CreateGameObject("ChildOfInactive")->SetParent(parent);

	engine::GameObject* doomed = scene.CreateGameObject("Doomed");

	REQUIRE(scene.GetObjectCount() == 6);
	REQUIRE(scene.GetActiveObjectCount() == 3);

	// An object that is destroyed this frame no longer counts, although it is cleaned up at the end of the frame.
	scene.Destroy(doomed);
	REQUIRE(scene.GetObjectCount() == 6);
	REQUIRE(scene.GetActiveObjectCount() == 2);

	SceneTestAccess::EndFrame(scene);
	REQUIRE(scene.GetObjectCount() == 5);
	REQUIRE(scene.GetActiveObjectCount() == 2);
}

// UT04.14
TEST_CASE("the graph keeps all frames while less than 2 seconds have passed", "[US04][Medium]")
{
	FpsCounter counter;
	Feed(counter, 8, EighthSecond); // 1 second

	REQUIRE(counter.GetFrameTimes().size() == 8);
}

// UT04.15
TEST_CASE("the graph keeps only the last 2 seconds", "[US04][Medium]")
{
	FpsCounter counter;
	Feed(counter, 24, EighthSecond); // 3 seconds

	// 16 frames of 1/8 s are exactly 2 seconds.
	REQUIRE(counter.GetFrameTimes().size() == 16);
}

// UT04.16
TEST_CASE("one frame that is longer than the window is kept", "[US04][Medium]")
{
	FpsCounter counter;
	counter.Update(3.0f, 0);

	REQUIRE(counter.GetFrameTimes().size() == 1);
}

// UT04.17
TEST_CASE("frames without a duration are not part of the graph", "[US04][Medium]")
{
	FpsCounter counter;
	counter.Update(0.0f, 0); // the first frame has no delta
	counter.Update(-1.0f, 0);

	REQUIRE(counter.GetFrameTimes().empty());

	const std::vector<float> columns = counter.GetGraphColumns(8);
	REQUIRE(columns.size() == 8);
	REQUIRE(std::all_of(columns.begin(), columns.end(), [](float column) { return column == 0.0f; }));
}

// UT04.18
TEST_CASE("the newest frames are on the right of the graph", "[US04][Medium]")
{
	FpsCounter counter;
	Feed(counter, 4, EighthSecond); // 0.5 s of data, in a window of 2 s

	// 8 columns of 0.25 s: 0.5 s fills the 2 right columns, the rest has no data yet.
	const std::vector<float> columns = counter.GetGraphColumns(8);
	const std::vector<float> expected{ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 125.0f, 125.0f };
	REQUIRE(columns == expected);
}

// UT04.19
TEST_CASE("a long frame is visible in the graph as a high column", "[US04][Medium]")
{
	FpsCounter counter;
	Feed(counter, 40, SixtyFourthSecond); // 0.625 s smooth
	counter.Update(0.25f, 0);             // a stutter of 250 ms
	Feed(counter, 40, SixtyFourthSecond); // 0.625 s smooth again

	// 8 columns of 0.25 s. The stutter lies 0.625 s to 0.875 s ago: it covers two columns.
	const std::vector<float> columns = counter.GetGraphColumns(8);
	const std::vector<float> expected{ 0.0f, 0.0f, 15.625f, 15.625f, 250.0f, 250.0f, 15.625f, 15.625f };
	REQUIRE(columns == expected);
}

// UT04.20
TEST_CASE("a stutter leaves the graph after 2 seconds", "[US04][Medium]")
{
	const auto peakOf = [](const FpsCounter& counter)
	{
		const std::vector<float> columns = counter.GetGraphColumns(16);
		return *std::max_element(columns.begin(), columns.end());
	};

	FpsCounter counter;
	counter.Update(0.25f, 0);

	// 15 frames of 1/8 s later (1.875 s) the stutter is still in the window.
	Feed(counter, 15, EighthSecond);
	REQUIRE(peakOf(counter) == Catch::Approx(250.0f));

	// One more frame and the newer frames fill the whole 2 seconds: the stutter is gone.
	Feed(counter, 1, EighthSecond);
	REQUIRE(peakOf(counter) == Catch::Approx(125.0f));
}

// UT04.21
TEST_CASE("the graph draws one bar per column with data", "[US04][Medium]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	counter.Toggle();
	Feed(counter, 128, SixtyFourthSecond); // exactly 2 seconds: every column has data
	counter.Render();

	REQUIRE(BarsOf(renderer).size() == FpsCounter::GraphColumnCount);
}

// UT04.22
TEST_CASE("the graph draws no bars without data", "[US04][Medium]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	counter.Toggle();
	counter.Render();

	REQUIRE(renderer.rects.size() == 1); // only the panel
}

// UT04.23
TEST_CASE("a steady frame rate gives low bars on a fixed scale", "[US04][Medium]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	counter.Toggle();
	Feed(counter, 128, SixtyFourthSecond);
	counter.Render();

	// Below 33.4 ms the scale does not zoom in: 15.625 ms is a bit less than half of the graph.
	const float expectedHeight = 15.625f / 33.4f * FpsCounter::GraphHeight;
	for (const test::DrawnRect& bar : BarsOf(renderer))
		REQUIRE(bar.size.y == Catch::Approx(expectedHeight));
}

// UT04.24
TEST_CASE("a stutter is the highest bar and has a different color", "[US04][Medium]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	counter.Toggle();
	Feed(counter, 40, SixtyFourthSecond);
	counter.Update(0.25f, 0);
	Feed(counter, 40, SixtyFourthSecond);
	counter.Render();

	const std::vector<test::DrawnRect> bars = BarsOf(renderer);
	REQUIRE_FALSE(bars.empty());

	const auto byHeight = [](const test::DrawnRect& a, const test::DrawnRect& b)
	{
		return a.size.y < b.size.y;
	};
	const test::DrawnRect tallest = *std::max_element(bars.begin(), bars.end(), byHeight);
	const test::DrawnRect shortest = *std::min_element(bars.begin(), bars.end(), byHeight);

	// The stutter (250 ms) fills the whole graph, a smooth frame (15.625 ms) is 1/16 of it.
	REQUIRE(tallest.size.y == Catch::Approx(FpsCounter::GraphHeight));
	REQUIRE(shortest.size.y == Catch::Approx(FpsCounter::GraphHeight / 16.0f));

	// Not only taller: also another color, so it also stands out at a glance.
	REQUIRE(tallest.color.g < shortest.color.g);
}

// UT04.25
TEST_CASE("all bars stand on the same baseline inside the panel", "[US04][Medium]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	counter.Toggle();
	Feed(counter, 40, SixtyFourthSecond);
	counter.Update(0.25f, 0);
	Feed(counter, 40, SixtyFourthSecond);
	counter.Render();

	const test::DrawnRect panel = renderer.rects[0];
	const std::vector<test::DrawnRect> bars = BarsOf(renderer);
	REQUIRE_FALSE(bars.empty());

	const float baseline = bars[0].position.y + bars[0].size.y;
	for (const test::DrawnRect& bar : bars)
	{
		REQUIRE(bar.position.y + bar.size.y == Catch::Approx(baseline));
		REQUIRE(bar.position.x >= panel.position.x);
		REQUIRE(bar.position.x + bar.size.x <= panel.position.x + panel.size.x);
		REQUIRE(bar.position.y >= panel.position.y);
	}
	REQUIRE(baseline <= panel.position.y + panel.size.y);
}

// UT04.26
TEST_CASE("the graph keeps filling while the overlay is hidden", "[US04][Medium]")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	FpsCounter counter;
	Feed(counter, 128, SixtyFourthSecond); // hidden the whole time
	counter.Toggle();
	counter.Render();

	// Directly after switching on there is already a full graph.
	REQUIRE(BarsOf(renderer).size() == FpsCounter::GraphColumnCount);
}

// UT04.27
TEST_CASE("rendering without a renderer does nothing", "[US04][Minimum]")
{
	FpsCounter counter;
	counter.Toggle();
	Feed(counter, 8, SixteenthSecond);

	REQUIRE_NOTHROW(counter.Render());
}
