add_executable(engine_tests
	level_loader_tests.cpp
)

target_link_libraries(engine_tests PRIVATE engine)

if(MSVC)
	target_compile_options(engine_tests PRIVATE /W4 /external:anglebrackets /external:W0)
endif()

set_target_properties(engine_tests PROPERTIES
	RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests"
	RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/tests/Debug"
	RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/tests/Release"
	RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_BINARY_DIR}/tests/RelWithDebInfo"
	RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_BINARY_DIR}/tests/MinSizeRel"
)

add_test(NAME level_loader COMMAND engine_tests)
