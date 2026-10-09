cmake_minimum_required(VERSION 3.5)
project(Silvermoon)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL.git"
    GIT_TAG        "release-3.2.0"
    OVERRIDE_FIND_PACKAGE
    SOURCE_DIR     "${CMAKE_CURRENT_SOURCE_DIR}/vendored/SDL"
)

set(SDLTTF_VENDORED ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL3_ttf
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL_ttf.git"
    GIT_TAG        "release-3.2.0"
    OVERRIDE_FIND_PACKAGE
    SOURCE_DIR     "${CMAKE_CURRENT_SOURCE_DIR}/vendored/SDL_ttf"
    # GIT_SUBMODULES_RECURSIVE ON
)

FetchContent_MakeAvailable(SDL3 SDL3_ttf)
add_executable(Silvermoon)

target_sources(Silvermoon
    PRIVATE
        src/main.cpp
        src/player.cpp
)

target_link_libraries(Silvermoon PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf)
