add_executable(game
	src/main.cpp
	src/PlayerController.cpp
	src/CameraFollow.cpp
)

target_include_directories(game PRIVATE src)
target_link_libraries(game PRIVATE engine)

if(MSVC)
	target_compile_options(game PRIVATE /W4 /external:anglebrackets /external:W0)
endif()

set_target_properties(game PROPERTIES
	RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/game"
	RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/game/Debug"
	RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/game/Release"
	RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_BINARY_DIR}/game/RelWithDebInfo"
	RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_BINARY_DIR}/game/MinSizeRel"
	VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:game>"
)

add_custom_command(TARGET game POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory
		${CMAKE_CURRENT_SOURCE_DIR}/assets
		$<TARGET_FILE_DIR:game>/assets
)
