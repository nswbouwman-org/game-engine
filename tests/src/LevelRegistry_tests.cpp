#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <memory>
#include <string>

#include <engine/level/LevelRegistry.h>
#include <engine/world/SceneManager.h>

namespace
{
	std::filesystem::path TestDirectory()
	{
		const std::filesystem::path directory = std::filesystem::temp_directory_path() / "game-engine-us105-registry";
		std::filesystem::create_directories(directory);
		return directory;
	}
} // namespace

TEST_CASE("level registry create reorder delete and save", "[US105]")
{
	const std::filesystem::path dir = TestDirectory();
	const std::filesystem::path manifest = dir / "levels.json";
	const std::string templateJson = R"({"version":1,"name":"x","objects":[]})";

	engine::LevelRegistry registry;
	REQUIRE(registry.CreateLevel("A", (dir / "A.json").string(), templateJson));
	REQUIRE(registry.CreateLevel("B", (dir / "B.json").string(), templateJson));
	REQUIRE(registry.Count() == 2);
	REQUIRE(registry.GetLevels()[0].id == "A");

	REQUIRE(registry.MoveLevel("A", 1));
	REQUIRE(registry.GetLevels()[0].id == "B");
	REQUIRE(registry.GetLevels()[1].id == "A");

	REQUIRE(registry.Save(manifest.string()));

	engine::LevelRegistry loaded;
	REQUIRE(loaded.Load(manifest.string()));
	REQUIRE(loaded.Count() == 2);
	REQUIRE(loaded.GetLevels()[0].id == "B");

	REQUIRE(loaded.DeleteLevel("B"));
	REQUIRE(loaded.Count() == 1);
	REQUIRE(loaded.Find("A") != nullptr);
}

TEST_CASE("level registry apply clears and registers levels", "[US105]")
{
	engine::LevelRegistry registry;
	registry.AddImported("One", "assets/levels/one.json");
	registry.AddImported("Two", "assets/levels/two.json");

	engine::SceneManager scenes;
	scenes.RegisterLevel("Old", [] { return std::make_unique<engine::Scene>(); });
	REQUIRE(scenes.GetLevelCount() == 1);

	registry.ApplyTo(scenes,
		[](engine::SceneManager& manager, const engine::LevelEntry& entry)
		{
			manager.RegisterLevel(entry.id, [] { return std::make_unique<engine::Scene>(); });
		});

	REQUIRE(scenes.GetLevelCount() == 2);
	REQUIRE(scenes.GetLevelOrder()[0] == "One");
	REQUIRE(scenes.GetLevelOrder()[1] == "Two");
}
