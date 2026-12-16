#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "editor/EditorMath.h"
#include "engine/world/Camera.h"

TEST_CASE("screen and world convert through the camera view", "[US105]")
{
	engine::Camera camera;
	camera.GetTransform().position = { 400.0f, 300.0f };
	camera.zoom = 1.0f;
	const engine::Point window{ 800.0f, 600.0f };

	const engine::Point screen{ 400.0f, 300.0f };
	const engine::Point world = engine::editor_math::ScreenToWorld(screen, window, camera);
	REQUIRE(world.x == Catch::Approx(400.0f));
	REQUIRE(world.y == Catch::Approx(300.0f));

	const engine::Point back = engine::editor_math::WorldToScreen(world, window, camera);
	REQUIRE(back.x == Catch::Approx(400.0f));
	REQUIRE(back.y == Catch::Approx(300.0f));
}

TEST_CASE("aabb hit test", "[US105]")
{
	REQUIRE(engine::editor_math::PointInAabb({ 10.0f, 10.0f }, { 10.0f, 10.0f }, 5.0f, 5.0f));
	REQUIRE_FALSE(engine::editor_math::PointInAabb({ 20.0f, 10.0f }, { 10.0f, 10.0f }, 5.0f, 5.0f));
}
