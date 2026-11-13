set(GAME_SOURCES
	src/main.cpp
)

file(GLOB_RECURSE GAME_HEADERS CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)

add_executable(game
	${GAME_SOURCES}
	${GAME_HEADERS}
)

target_include_directories(game PRIVATE src)
target_link_libraries(game PRIVATE engine)

if(MSVC)
	target_compile_options(game PRIVATE /W4 /external:anglebrackets /external:W0)
endif()

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/src" PREFIX "Source Files" FILES ${GAME_SOURCES})
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/src" PREFIX "Header Files" FILES ${GAME_HEADERS})

set_target_properties(game PROPERTIES
	RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/game"
	RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/game/Debug"
	RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/game/Release"
	RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_BINARY_DIR}/game/RelWithDebInfo"
	RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_BINARY_DIR}/game/MinSizeRel"
	VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:game>"
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
	add_custom_command(TARGET game POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_directory
			${CMAKE_CURRENT_SOURCE_DIR}/assets
			$<TARGET_FILE_DIR:game>/assets
	)
endif()
