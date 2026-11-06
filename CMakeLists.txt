cmake_minimum_required(VERSION 3.21)
project(SilvermoonWorkspace LANGUAGES CXX)

# Workspace-level tooling only. Everything game specific lives in game/, and
# the engine is added from there (see game/cmake/dependencies.cmake).

# Compilation database for clangd.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ctest expects its test file in the build root, so enable_testing() has to be
# called here and not inside game/.
option(BUILD_TESTING "Build the test suite" ON)
if(BUILD_TESTING)
    enable_testing()
endif()

add_subdirectory(game)

# Copy compile_commands.json next to the sources (for clangd).
if(EXISTS "${CMAKE_BINARY_DIR}/compile_commands.json")
    file(COPY "${CMAKE_BINARY_DIR}/compile_commands.json" DESTINATION "${CMAKE_SOURCE_DIR}")
endif()