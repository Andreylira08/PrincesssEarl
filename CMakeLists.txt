cmake_minimum_required(VERSION 3.30)
project(PrincessEarl C CXX)
set(CMAKE_CXX_STANDARD 23)

include(FetchContent)
FetchContent_Declare(SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.2.0)
FetchContent_MakeAvailable(SDL3)

add_executable(PrincessEarl 01-hello-sdl3/01-hello-sdl3.cpp)
target_link_libraries(PrincessEarl PRIVATE SDL3::SDL3)