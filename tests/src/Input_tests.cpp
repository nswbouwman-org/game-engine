#include <filesystem>
#include <fstream>
#include <memory>
#include <string>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <engine/components/BehaviourScript.h>
#include <engine/input/IKeyListener.h>
#include <engine/input/Input.h>
#include <engine/input/KeyNames.h>

#include "facades/IInputFacade.h"
#include "input/ClickClaim.h"
#include "input/InputActions.h"
#include "mocks/MockInputFacade.h"
#include "mocks/ServiceLocatorGuard.h"

using engine::Input;
using engine::KeyCode;
using engine::MouseButton;

namespace
{

	// Writes a temporary input configuration file and returns its path.
	std::string WriteConfig(const std::string& fileName, const std::string& content)
	{
		const std::filesystem::path path = std::filesystem::temp_directory_path() / fileName;
		std::ofstream(path) << content;
		return path.string();
	}

	const std::string ValidConfig = R"({ "actions": { "Jump": ["Space"], "MoveLeft": ["Left", "A"],
		"Fire": ["MouseLeft"] } })";

	// Fake input and an empty action mapping, registered for one test.
	struct InputFixture
	{
			test::MockInputFacade input;
			engine::InputActions actions;
			test::ServiceLocatorGuard<engine::IInputFacade> inputGuard{ &input };
			test::ServiceLocatorGuard<engine::InputActions> actionsGuard{ &actions };
	};

	// A script that receives key events, the way a game script would.
	class KeyCounter : public engine::BehaviourScript, public engine::IKeyListener
	{
		public:
			explicit KeyCounter(int& pressed)
				: m_pressed(pressed)
			{
			}

			void OnStart() override { ListenToKeys(); }
			void OnKeyPressed(KeyCode /*key*/) override { ++m_pressed; }
			void OnKeyReleased(KeyCode /*key*/) override {}

		private:
			int& m_pressed;
	};

} // namespace

// UT03.1
TEST_CASE("a key is Pressed in its first frame, then Held, then Released", "[US03][Minimum]")
{
	InputFixture fixture;

	fixture.input.Press(KeyCode::Space);
	REQUIRE(Input::GetKeyDown(KeyCode::Space));
	REQUIRE(Input::GetKey(KeyCode::Space));

	fixture.input.NextFrame();
	REQUIRE_FALSE(Input::GetKeyDown(KeyCode::Space));
	REQUIRE(Input::GetKey(KeyCode::Space));

	fixture.input.Release(KeyCode::Space);
	REQUIRE(Input::GetKeyUp(KeyCode::Space));
	REQUIRE_FALSE(Input::GetKey(KeyCode::Space));
}

// UT03.2
TEST_CASE("several keys can be held at the same time", "[US03][Minimum]")
{
	InputFixture fixture;

	fixture.input.Press(KeyCode::W);
	fixture.input.Press(KeyCode::D);
	fixture.input.Press(KeyCode::Space);

	REQUIRE(Input::GetKey(KeyCode::W));
	REQUIRE(Input::GetKey(KeyCode::D));
	REQUIRE(Input::GetKey(KeyCode::Space));
	REQUIRE_FALSE(Input::GetKey(KeyCode::S));
}

// UT03.3
TEST_CASE("mouse position and mouse buttons are available", "[US03][Minimum]")
{
	InputFixture fixture;
	fixture.input.mousePosition = { 320.0f, 240.0f };
	fixture.input.Press(MouseButton::Left);

	REQUIRE(Input::GetMousePosition().x == Catch::Approx(320.0f));
	REQUIRE(Input::GetMousePosition().y == Catch::Approx(240.0f));
	REQUIRE(Input::GetMouseButtonDown(MouseButton::Left));
	REQUIRE_FALSE(Input::GetMouseButton(MouseButton::Right));
}

// UT03.4
TEST_CASE("key names from the configuration file are recognised", "[US03][Medium]")
{
	REQUIRE(engine::KeyCodeFromName("Space") == KeyCode::Space);
	REQUIRE(engine::KeyCodeFromName("space") == KeyCode::Space); // case does not matter
	REQUIRE(engine::MouseButtonFromName("MouseLeft") == MouseButton::Left);
	REQUIRE(engine::ToName(KeyCode::F12) == "F12");
	REQUIRE_FALSE(engine::KeyCodeFromName("NoSuchKey").has_value());
}

// UT03.5
TEST_CASE("an action from the configuration file is Pressed, Held and Released", "[US03][Medium]")
{
	InputFixture fixture;
	REQUIRE(Input::LoadActions(WriteConfig("us03_valid.json", ValidConfig)));

	fixture.input.Press(KeyCode::Space);
	REQUIRE(Input::GetActionDown("Jump"));
	REQUIRE(Input::GetAction("Jump"));

	fixture.input.NextFrame();
	REQUIRE_FALSE(Input::GetActionDown("Jump"));
	REQUIRE(Input::GetAction("Jump"));

	fixture.input.Release(KeyCode::Space);
	REQUIRE(Input::GetActionUp("Jump"));
	REQUIRE_FALSE(Input::GetAction("Jump"));
}

// UT03.6
TEST_CASE("an action works with each of its keys and with mouse buttons", "[US03][Medium]")
{
	InputFixture fixture;
	REQUIRE(Input::LoadActions(WriteConfig("us03_valid.json", ValidConfig)));

	fixture.input.Press(KeyCode::A);
	REQUIRE(Input::GetAction("MoveLeft"));
	fixture.input.Release(KeyCode::A);
	fixture.input.Press(KeyCode::Left);
	REQUIRE(Input::GetAction("MoveLeft"));

	fixture.input.Press(MouseButton::Left);
	REQUIRE(Input::GetActionDown("Fire"));
}

// UT03.7
TEST_CASE("a missing or broken configuration file does not crash and keeps the old mapping", "[US03][Medium]")
{
	InputFixture fixture;
	REQUIRE(Input::LoadActions(WriteConfig("us03_valid.json", ValidConfig)));

	REQUIRE_FALSE(Input::LoadActions("this/file/does/not/exist.json"));
	REQUIRE_FALSE(Input::LoadActions(WriteConfig("us03_broken.json", "{ this is not json")));
	REQUIRE_FALSE(Input::LoadActions(WriteConfig("us03_no_actions.json", R"({ "keys": {} })")));

	// The previous mapping still works.
	fixture.input.Press(KeyCode::Space);
	REQUIRE(Input::GetAction("Jump"));
}

// UT03.8
TEST_CASE("unknown key names and unknown actions are ignored", "[US03][Medium]")
{
	InputFixture fixture;
	REQUIRE(
		Input::LoadActions(WriteConfig("us03_unknown.json", R"({ "actions": { "Jump": ["NoSuchKey", "Space"] } })")));

	fixture.input.Press(KeyCode::Space);
	REQUIRE(Input::GetAction("Jump"));               // the valid key still works
	REQUIRE_FALSE(Input::GetAction("NoSuchAction")); // unknown action: false, no crash
}

// UT03.9
TEST_CASE("a script receives key events and unregisters itself when it is destroyed", "[US03][Medium]")
{
	InputFixture fixture;
	int pressed = 0;
	auto script = std::make_unique<KeyCounter>(pressed);

	script->OnStart(); // ListenToKeys()
	fixture.input.Press(KeyCode::E);
	REQUIRE(pressed == 1);

	script.reset(); // the destructor of BehaviourScript unregisters the listener
	REQUIRE(fixture.input.keyListeners.empty());

	fixture.input.Press(KeyCode::Q); // no call to a destroyed script
	REQUIRE(pressed == 1);
}

TEST_CASE("a claimed click is no longer a new press", "[US03]")
{
	InputFixture fixture;
	REQUIRE(Input::LoadActions(WriteConfig("us03_claim.json", ValidConfig)));

	fixture.input.Press(MouseButton::Left);
	fixture.input.Press(KeyCode::Space);
	REQUIRE(Input::GetMouseButtonDown(MouseButton::Left));
	REQUIRE(Input::GetActionDown("Fire"));

	{
		engine::ClickClaim claim;
		REQUIRE_FALSE(Input::GetMouseButtonDown(MouseButton::Left));
		REQUIRE(Input::GetMouseButton(MouseButton::Left));
		REQUIRE_FALSE(Input::GetActionDown("Fire"));
		REQUIRE(Input::GetAction("Fire"));
		REQUIRE(Input::GetKeyDown(KeyCode::Space));
	}

	REQUIRE(Input::GetMouseButtonDown(MouseButton::Left));
	REQUIRE(Input::GetActionDown("Fire"));
}
