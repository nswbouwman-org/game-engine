set(ENGINE_SOURCES
	src/Engine.cpp
	src/core/Clock.cpp
	src/core/Keyboard.cpp
	src/core/Logger.cpp
	src/world/GameObject.cpp
	src/world/Scene.cpp
	src/world/SceneManager.cpp
	src/components/BehaviourScript.cpp
	src/components/BoxCollider.cpp
	src/components/Component.cpp
	src/components/ScriptRegistry.cpp
	src/components/Sprite.cpp
	src/level/LevelLoader.cpp
	src/facades/AudioFacade.cpp
	src/facades/InputFacade.cpp
	src/facades/RenderFacade.cpp
)

file(GLOB_RECURSE ENGINE_PUBLIC_HEADERS CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
)
file(GLOB_RECURSE ENGINE_PRIVATE_HEADERS CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)

add_library(engine STATIC
	${ENGINE_SOURCES}
	${ENGINE_PUBLIC_HEADERS}
	${ENGINE_PRIVATE_HEADERS}
)

target_include_directories(engine
	PUBLIC include
	PRIVATE src
)

target_link_libraries(engine
	PRIVATE
		SFML::Graphics
		SFML::Window
		SFML::Audio
		SFML::System
		nlohmann_json::nlohmann_json
)

if(MSVC)
	target_compile_options(engine PRIVATE /W4 /external:anglebrackets /external:W0)
endif()

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/include" PREFIX "Header Files" FILES ${ENGINE_PUBLIC_HEADERS})
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/src" PREFIX "Source Files" FILES ${ENGINE_SOURCES} ${ENGINE_PRIVATE_HEADERS})

set_target_properties(engine PROPERTIES
	ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/engine"
	ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/engine/Debug"
	ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/engine/Release"
	ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_BINARY_DIR}/engine/RelWithDebInfo"
	ARCHIVE_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_BINARY_DIR}/engine/MinSizeRel"
)
