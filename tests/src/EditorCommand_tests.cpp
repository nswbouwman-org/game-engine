#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "editor/EditorCommand.h"
#include "engine/components/Sprite.h"
#include "engine/world/Scene.h"

TEST_CASE("editor history undoes move add and delete", "[US105]")
{
	engine::Scene scene;
	engine::GameObject* rock = scene.CreateGameObject("Rock");
	rock->GetTransform().position = { 10.0f, 20.0f };
	rock->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/rock.bmp";

	engine::EditorHistory history;
	history.Record(std::make_unique<engine::SetTransformCommand>("Rock", engine::Point{ 10.0f, 20.0f }, 0.0f,
		engine::Point{ 1.0f, 1.0f }, engine::Point{ 40.0f, 50.0f }, 0.0f, engine::Point{ 1.0f, 1.0f }));
	rock->GetTransform().position = { 40.0f, 50.0f };

	history.Undo(scene);
	REQUIRE(scene.FindByName("Rock")->GetTransform().position.x == Catch::Approx(10.0f));
	history.Redo(scene);
	REQUIRE(scene.FindByName("Rock")->GetTransform().position.x == Catch::Approx(40.0f));

	engine::ObjectSnapshot tree;
	tree.name = "Tree";
	tree.texturePath = "assets/sprites/tree.bmp";
	tree.position = { 1.0f, 2.0f };
	history.Execute(std::make_unique<engine::AddObjectCommand>(tree), scene);
	REQUIRE(scene.FindByName("Tree") != nullptr);

	history.Undo(scene);
	REQUIRE(scene.FindByName("Tree") == nullptr);

	engine::ObjectSnapshot doomed = engine::CaptureObject(*scene.FindByName("Rock"));
	history.Execute(std::make_unique<engine::DeleteObjectCommand>(doomed), scene);
	REQUIRE(scene.FindByName("Rock") == nullptr);
	history.Undo(scene);
	REQUIRE(scene.FindByName("Rock") != nullptr);
}

TEST_CASE("editor history undoes scale", "[US105]")
{
	engine::Scene scene;
	engine::GameObject* rock = scene.CreateGameObject("Rock");
	rock->GetTransform().scale = { 1.0f, 1.0f };

	engine::EditorHistory history;
	history.Record(std::make_unique<engine::SetTransformCommand>("Rock", engine::Point{ 0.0f, 0.0f }, 0.0f,
		engine::Point{ 1.0f, 1.0f }, engine::Point{ 0.0f, 0.0f }, 0.0f, engine::Point{ 1.5f, 1.5f }));
	rock->GetTransform().scale = { 1.5f, 1.5f };

	history.Undo(scene);
	REQUIRE(scene.FindByName("Rock")->GetTransform().scale.x == Catch::Approx(1.0f));
	history.Redo(scene);
	REQUIRE(scene.FindByName("Rock")->GetTransform().scale.x == Catch::Approx(1.5f));
}
