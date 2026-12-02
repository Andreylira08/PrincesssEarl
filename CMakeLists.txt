cmake_minimum_required(VERSION 3.25)
project(PrincesssEarl VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        main
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(SDL3)

set(SOURCES
    src/main.cpp
    src/core/Game.cpp
    src/core/Window.cpp
    src/input/Input.cpp
    src/world/TileMap.cpp
    src/entity/Character.cpp
)

add_executable(PrincesssEarl ${SOURCES})

target_include_directories(PrincesssEarl PRIVATE src)

target_link_libraries(PrincesssEarl PRIVATE SDL3::SDL3)

target_compile_options(PrincesssEarl PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)
