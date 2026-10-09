cmake_minimum_required(VERSION 3.14)
project(NewProject)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

add_executable(game)

target_sources(game
    PRIVATE
        src/main.cpp
)

target_link_libraries(game PRIVATE SDL3::SDL3)