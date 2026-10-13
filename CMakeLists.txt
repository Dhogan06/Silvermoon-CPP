cmake_minimum_required(VERSION 3.5)
project(Silvermoon)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- 1. Load User Configurations (Updated path) ---
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cmake/project-config.cmake")
    include(cmake/project-config.cmake)
else()
    message(FATAL_ERROR "Configuration file 'cmake/project-config.cmake' missing!")
endif()

# --- 2. Load Build Configuration Modules ---
include(cmake/build-profiles.cmake)

# --- 3. Gather Dependencies via FetchContent ---
include(cmake/dependencies.cmake)

# --- 4. Target Generation & Link Mappings ---
add_executable(Silvermoon)

target_sources(Silvermoon
    PRIVATE
        ${SILVERMOON_SOURCES}
)

if(SILVERMOON_STATIC)
    target_link_libraries(Silvermoon PRIVATE SDL3::SDL3-static SDL3_ttf::SDL3_ttf)
else()
    target_link_libraries(Silvermoon PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf)
endif()

if(MINGW)
    target_link_options(Silvermoon PRIVATE -static -static-libgcc -static-libstdc++)
    target_link_options(Silvermoon PRIVATE -mwindows)
endif()

# --- 5. Mount Script Utilities & Hooks ---
include(cmake/targets.cmake)
