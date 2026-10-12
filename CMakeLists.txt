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

# Crucial for SDL_ttf: This tells it to build its own bundled dependencies (like FreeType) 
# instead of looking for host system Linux library versions during cross-compilation.
set(SDLTTF_VENDORED ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL3_ttf
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL_ttf.git"
    GIT_TAG        "release-3.2.0"
    OVERRIDE_FIND_PACKAGE
    SOURCE_DIR     "${CMAKE_CURRENT_SOURCE_DIR}/vendored/SDL_ttf"
)

FetchContent_MakeAvailable(SDL3 SDL3_ttf)

add_executable(Silvermoon)

target_sources(Silvermoon
    PRIVATE
        src/main.cpp
        src/player.cpp
        src/layers.cpp
)

target_link_libraries(Silvermoon PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf)

# --- Windows Cross-Compilation Options ---
if(MINGW)
    # Statically links standard C/C++ runtime engines so the application 
    # doesn't crash on Windows due to missing Linux-host DLL dependencies.
    target_link_options(Silvermoon PRIVATE -static -static-libgcc -static-libstdc++)
    
    # Optional: Un-comment the line below if you want to hide the Windows console window 
    # background pop-up when launching your graphical SDL game application.
    # target_link_options(Silvermoon PRIVATE -mwindows)
endif()
