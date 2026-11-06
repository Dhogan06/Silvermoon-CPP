cmake_minimum_required(VERSION 3.21)

project(Silvermoon LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(${CMAKE_CURRENT_LIST_DIR}/cmake/config.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/cmake/profiles.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/cmake/dependencies.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/cmake/targets.cmake)


# The Silvermoon target now exists; src/ attaches its source files to it.
add_subdirectory(src)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()