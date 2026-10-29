cmake_minimum_required(VERSION 3.24)
project(game-engine LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.1)
FetchContent_MakeAvailable(SFML)

add_subdirectory(engine)
add_subdirectory(game)