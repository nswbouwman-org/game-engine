#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <engine/ui/HealthBar.h>
#include <engine/ui/UIObject.h>

#include "facades/IRenderFacade.h"
#include "mocks/MockRenderFacade.h"
#include "mocks/ServiceLocatorGuard.h"

namespace
{

	class HealthBarProbe : public engine::HealthBar
	{
		public:
			using engine::HealthBar::RenderSelf;
	};

} // namespace

TEST_CASE("UIObject TopLeft anchor uses offset from top-left")
{
	test::MockRenderFacade renderer;
	renderer.windowSize = { 800.0f, 600.0f };
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	engine::UIObject ui;
	ui.anchor = engine::UIAnchor::TopLeft;
	ui.GetTransform().position = { 16.0f, 24.0f };

	const engine::Point pos = ui.GetScreenPosition();
	REQUIRE(pos.x == Catch::Approx(16.0f));
	REQUIRE(pos.y == Catch::Approx(24.0f));
}

TEST_CASE("UIObject TopRight anchor stays pinned when window size changes")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	engine::UIObject ui;
	ui.anchor = engine::UIAnchor::TopRight;
	ui.GetTransform().position = { -100.0f, 16.0f };

	renderer.windowSize = { 1280.0f, 720.0f };
	engine::Point pos = ui.GetScreenPosition();
	REQUIRE(pos.x == Catch::Approx(1180.0f));
	REQUIRE(pos.y == Catch::Approx(16.0f));

	renderer.windowSize = { 1920.0f, 1080.0f };
	pos = ui.GetScreenPosition();
	REQUIRE(pos.x == Catch::Approx(1820.0f));
	REQUIRE(pos.y == Catch::Approx(16.0f));
}

TEST_CASE("UIObject Center anchor places offset from screen center")
{
	test::MockRenderFacade renderer;
	renderer.windowSize = { 1000.0f, 800.0f };
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	engine::UIObject ui;
	ui.anchor = engine::UIAnchor::Center;
	ui.GetTransform().position = { -50.0f, -20.0f };

	const engine::Point pos = ui.GetScreenPosition();
	REQUIRE(pos.x == Catch::Approx(450.0f));
	REQUIRE(pos.y == Catch::Approx(380.0f));
}

TEST_CASE("HealthBar draws fill at half width for 50 percent health")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	HealthBarProbe bar;
	bar.anchor = engine::UIAnchor::TopLeft;
	bar.GetTransform().position = { 10.0f, 10.0f };
	bar.width = 200.0f;
	bar.height = 20.0f;
	bar.maxHealth = 100.0f;
	bar.health = 50.0f;

	bar.RenderSelf();

	REQUIRE(renderer.rects.size() == 2);
	REQUIRE(renderer.rects[0].size.x == Catch::Approx(200.0f));
	REQUIRE(renderer.rects[1].size.x == Catch::Approx(100.0f));
	REQUIRE(renderer.rects[1].size.y == Catch::Approx(20.0f));
}

TEST_CASE("HealthBar clamps fill to full bar when health exceeds max")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	HealthBarProbe bar;
	bar.width = 200.0f;
	bar.height = 20.0f;
	bar.maxHealth = 100.0f;
	bar.health = 150.0f;

	bar.RenderSelf();

	REQUIRE(renderer.rects.size() == 2);
	REQUIRE(renderer.rects[1].size.x == Catch::Approx(200.0f));
}

TEST_CASE("HealthBar draws only background when health is zero")
{
	test::MockRenderFacade renderer;
	test::ServiceLocatorGuard<engine::IRenderFacade> guard(&renderer);

	HealthBarProbe bar;
	bar.width = 200.0f;
	bar.height = 20.0f;
	bar.maxHealth = 100.0f;
	bar.health = 0.0f;

	bar.RenderSelf();

	REQUIRE(renderer.rects.size() == 1);
	REQUIRE(renderer.rects[0].size.x == Catch::Approx(200.0f));
}
