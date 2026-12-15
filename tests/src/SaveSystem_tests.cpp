#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include <engine/save/SaveData.h>
#include <engine/save/SaveSystem.h>

namespace
{

	struct SaveSandbox
	{
			std::filesystem::path directory;

			SaveSandbox()
			{
				directory = std::filesystem::temp_directory_path() / "game-engine-us11";
				std::error_code error;
				std::filesystem::remove_all(directory, error);
				std::filesystem::create_directories(directory);
				engine::SaveSystem::SetDirectory(directory.string());
			}

			~SaveSandbox()
			{
				engine::SaveSystem::SetDirectory("saves");
				std::error_code error;
				std::filesystem::remove_all(directory, error);
			}

			std::filesystem::path File(const std::string& slot) const { return directory / (slot + ".json"); }
	};

	void WriteFile(const std::filesystem::path& path, const std::string& contents)
	{
		std::ofstream stream(path, std::ios::binary);
		stream << contents;
	}

	std::string ReadFile(const std::filesystem::path& path)
	{
		std::ifstream stream(path, std::ios::binary);
		std::ostringstream buffer;
		buffer << stream.rdbuf();
		return buffer.str();
	}

	std::string CaptureErrors(const auto& action)
	{
		std::stringstream buffer;
		std::streambuf* previous = std::cerr.rdbuf(buffer.rdbuf());
		try
		{
			action();
		}
		catch (...)
		{
			std::cerr.rdbuf(previous);
			throw;
		}
		std::cerr.rdbuf(previous);
		return buffer.str();
	}

} // namespace

// UT11.1
TEST_CASE("a missing save starts empty and creates no file", "[US11]")
{
	const SaveSandbox sandbox;
	engine::SaveData data;

	const std::string errors = CaptureErrors([&] { REQUIRE(engine::SaveSystem::Load("slot1", data)); });

	REQUIRE(errors.empty());
	REQUIRE_FALSE(std::filesystem::exists(sandbox.File("slot1")));
	REQUIRE_FALSE(data.Has("level"));
	REQUIRE(data.GetInt("level", 7) == 7);
	REQUIRE(data.GetString("name", "fallback") == "fallback");
	REQUIRE(data.GetIntList("cleared").empty());
}

// UT11.2
TEST_CASE("numbers, strings, bools and lists round trip", "[US11]")
{
	const SaveSandbox sandbox;
	engine::SaveData data;

	data.SetInt("level", 3);
	data.SetNumber("playTime", 12.5);
	data.SetString("playerName", "Ada");
	data.SetString("motto", "say \"hi\"\nnext");
	data.SetBool("bowUnlocked", true);
	data.SetBool("shieldUnlocked", false);
	data.SetIntList("completedLevels", { 1, 2, 3 });
	data.SetNumberList("bestTimes", { 10.5, 8.25 });
	data.SetStringList("achievements", { "firstSteps", "explorer" });
	data.SetIntList("emptyInts", {});
	data.SetString("blank", "");
	data.SetInt("none", 0);

	REQUIRE(engine::SaveSystem::Save("slot1", data));
	data.Clear();
	REQUIRE_FALSE(data.Has("level"));

	REQUIRE(engine::SaveSystem::Load("slot1", data));
	REQUIRE(data.GetInt("level") == 3);
	REQUIRE(data.GetNumber("playTime") == Catch::Approx(12.5));
	REQUIRE(data.GetString("playerName") == "Ada");
	REQUIRE(data.GetString("motto") == "say \"hi\"\nnext");
	REQUIRE(data.GetBool("bowUnlocked") == true);
	REQUIRE(data.GetBool("shieldUnlocked", true) == false);
	REQUIRE(data.GetIntList("completedLevels") == std::vector<int>{ 1, 2, 3 });
	const std::vector<double> times = data.GetNumberList("bestTimes");
	REQUIRE(times.size() == 2);
	REQUIRE(times[0] == Catch::Approx(10.5));
	REQUIRE(times[1] == Catch::Approx(8.25));
	REQUIRE(data.GetStringList("achievements") == std::vector<std::string>{ "firstSteps", "explorer" });
	REQUIRE(data.Has("emptyInts"));
	REQUIRE(data.GetIntList("emptyInts").empty());
	REQUIRE(data.GetString("blank", "fallback").empty());
	REQUIRE(data.GetInt("none", 7) == 0);

	const std::string file = ReadFile(sandbox.File("slot1"));
	REQUIRE(file.find("\"type\": \"intList\"") != std::string::npos);
	REQUIRE(file.find("\"key\": \"emptyInts\"") != std::string::npos);

	engine::SaveData copy;
	REQUIRE(engine::SaveSystem::Load("slot1", copy));
	REQUIRE(engine::SaveSystem::Save("copy", copy));
	const std::string saved = ReadFile(sandbox.File("copy"));
	const std::size_t key = saved.find("\"key\": \"emptyInts\"");
	REQUIRE(key != std::string::npos);
	REQUIRE(saved.find("\"type\": \"intList\"", key) != std::string::npos);
}

// UT11.3
TEST_CASE("a key keeps its own type", "[US11]")
{
	const SaveSandbox sandbox;
	engine::SaveData data;

	data.SetInt("level", 3);
	REQUIRE(data.GetNumber("level", -1.0) == Catch::Approx(-1.0));
	REQUIRE(data.GetInt("level") == 3);

	data.SetString("level", "three");
	REQUIRE(data.GetInt("level", 9) == 9);
	REQUIRE(data.GetString("level") == "three");

	REQUIRE(engine::SaveSystem::Save("slot1", data));
	data.Clear();
	REQUIRE(engine::SaveSystem::Load("slot1", data));
	REQUIRE(data.GetString("level") == "three");
	REQUIRE(data.GetIntList("level").empty());
	REQUIRE(data.Has("level"));
}

// UT11.4
TEST_CASE("remove and clear forget values without deleting the file", "[US11]")
{
	const SaveSandbox sandbox;
	engine::SaveData data;

	data.SetInt("level", 2);
	data.SetString("name", "Ada");
	REQUIRE(engine::SaveSystem::Save("slot1", data));

	data.Remove("name");
	data.Remove("missing");
	REQUIRE_FALSE(data.Has("name"));
	REQUIRE(data.GetInt("level") == 2);

	data.Clear();
	REQUIRE_FALSE(data.Has("level"));
	REQUIRE(std::filesystem::exists(sandbox.File("slot1")));

	REQUIRE(engine::SaveSystem::Load("slot1", data));
	REQUIRE(data.GetInt("level") == 2);
	REQUIRE(data.GetString("name") == "Ada");
}

// UT11.5
TEST_CASE("a broken save keeps the values already in memory", "[US11]")
{
	const SaveSandbox sandbox;
	WriteFile(sandbox.File("slot1"), "{ this is not json");
	engine::SaveData data;
	data.SetInt("level", 4);

	const std::string errors = CaptureErrors([&] { REQUIRE_FALSE(engine::SaveSystem::Load("slot1", data)); });

	REQUIRE(data.GetInt("level") == 4);
	REQUIRE(errors.find(sandbox.File("slot1").string()) != std::string::npos);
	REQUIRE(errors.find("not valid JSON") != std::string::npos);
}

// UT11.6
TEST_CASE("an unsupported save version is refused", "[US11]")
{
	const SaveSandbox sandbox;
	WriteFile(sandbox.File("slot1"), R"({ "version": 99, "entries": [] })");
	engine::SaveData data;
	data.SetInt("level", 4);

	const std::string errors = CaptureErrors([&] { REQUIRE_FALSE(engine::SaveSystem::Load("slot1", data)); });

	REQUIRE(data.GetInt("level") == 4);
	REQUIRE(errors.find("version 99 is not supported") != std::string::npos);
	REQUIRE(errors.find(sandbox.File("slot1").string()) != std::string::npos);
}

// UT11.7
TEST_CASE("a value that does not match its type is refused", "[US11]")
{
	const SaveSandbox sandbox;
	WriteFile(sandbox.File("slot1"), R"({
		"version": 1,
		"entries": [ { "key": "level", "type": "int", "value": "three" } ]
	})");
	engine::SaveData data;
	data.SetString("keep", "yes");

	const std::string errors = CaptureErrors([&] { REQUIRE_FALSE(engine::SaveSystem::Load("slot1", data)); });

	REQUIRE(data.GetString("keep") == "yes");
	REQUIRE(errors.find("not an integer") != std::string::npos);
}

// UT11.8
TEST_CASE("a duplicate key is refused", "[US11]")
{
	const SaveSandbox sandbox;
	WriteFile(sandbox.File("slot1"), R"({
		"version": 1,
		"entries": [
			{ "key": "level", "type": "int", "value": 1 },
			{ "key": "level", "type": "int", "value": 2 }
		]
	})");
	engine::SaveData data;
	data.SetInt("level", 8);

	const std::string errors = CaptureErrors([&] { REQUIRE_FALSE(engine::SaveSystem::Load("slot1", data)); });

	REQUIRE(data.GetInt("level") == 8);
	REQUIRE(errors.find("listed twice") != std::string::npos);
}

// UT11.9
TEST_CASE("a bad slot name is refused", "[US11]")
{
	const SaveSandbox sandbox;
	engine::SaveData data;
	data.SetInt("level", 4);

	const std::string errors = CaptureErrors(
		[&]
		{
			REQUIRE_FALSE(engine::SaveSystem::Save("", data));
			REQUIRE_FALSE(engine::SaveSystem::Save("slot/name", data));
			REQUIRE_FALSE(engine::SaveSystem::Save("slot name", data));
			REQUIRE_FALSE(engine::SaveSystem::Save(std::string(65, 'a'), data));
			REQUIRE_FALSE(engine::SaveSystem::Load("..", data));
			REQUIRE_FALSE(engine::SaveSystem::Save("CON", data));
			REQUIRE_FALSE(engine::SaveSystem::Save("com1", data));
		});

	REQUIRE(data.GetInt("level") == 4);
	REQUIRE(errors.find("slot name") != std::string::npos);
	REQUIRE(errors.find("reserved") != std::string::npos);
	REQUIRE_FALSE(std::filesystem::exists(sandbox.directory.parent_path() / "escape.json"));
	REQUIRE_FALSE(std::filesystem::exists(sandbox.File("CON")));
	REQUIRE(engine::SaveSystem::Save(std::string(64, 'b'), data));
	REQUIRE(std::filesystem::exists(sandbox.File(std::string(64, 'b'))));
}

// UT11.10
TEST_CASE("save creates the directory", "[US11]")
{
	const SaveSandbox sandbox;
	const std::filesystem::path nested = sandbox.directory / "nested" / "saves";
	engine::SaveSystem::SetDirectory(nested.string());
	engine::SaveData data;
	data.SetInt("level", 1);

	REQUIRE(engine::SaveSystem::Save("slot1", data));
	REQUIRE(std::filesystem::exists(nested / "slot1.json"));
	REQUIRE(engine::SaveSystem::GetDirectory() == nested.string());
}

// UT11.11
TEST_CASE("saving onto a directory fails", "[US11]")
{
	const SaveSandbox sandbox;
	std::filesystem::create_directories(sandbox.File("slot1"));
	engine::SaveData data;
	data.SetInt("level", 6);

	const std::string errors = CaptureErrors([&] { REQUIRE_FALSE(engine::SaveSystem::Save("slot1", data)); });

	REQUIRE(data.GetInt("level") == 6);
	REQUIRE(errors.find("directory") != std::string::npos);
	REQUIRE(errors.find(sandbox.File("slot1").string()) != std::string::npos);
}

// UT11.12
TEST_CASE("two slots stay separate", "[US11]")
{
	const SaveSandbox sandbox;
	engine::SaveData first;
	first.SetInt("level", 1);
	REQUIRE(engine::SaveSystem::Save("one", first));

	engine::SaveData second;
	second.SetInt("level", 2);
	second.SetStringList("achievements", { "explorer" });
	REQUIRE(engine::SaveSystem::Save("two", second));

	engine::SaveData loaded;
	REQUIRE(engine::SaveSystem::Load("one", loaded));
	REQUIRE(loaded.GetInt("level") == 1);
	REQUIRE_FALSE(loaded.Has("achievements"));
	REQUIRE(second.GetInt("level") == 2);

	REQUIRE(engine::SaveSystem::Load("two", loaded));
	REQUIRE(loaded.GetInt("level") == 2);
	REQUIRE(loaded.GetStringList("achievements") == std::vector<std::string>{ "explorer" });
	REQUIRE(first.GetInt("level") == 1);
}

// UT11.13
TEST_CASE("loading a missing slot replaces only that save data", "[US11]")
{
	const SaveSandbox sandbox;
	engine::SaveData open;
	open.SetInt("level", 5);
	engine::SaveData other;
	other.SetString("name", "keep");

	REQUIRE(engine::SaveSystem::Load("fresh", open));
	REQUIRE_FALSE(open.Has("level"));
	REQUIRE(other.GetString("name") == "keep");
	REQUIRE_FALSE(std::filesystem::exists(sandbox.File("fresh")));
}

// UT11.14
TEST_CASE("an empty directory name falls back to saves", "[US11]")
{
	const SaveSandbox sandbox;
	engine::SaveSystem::SetDirectory("");
	REQUIRE(engine::SaveSystem::GetDirectory() == "saves");
}
