cmake_minimum_required(VERSION 3.21)
project(SilvermoonWorkspace LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(BUILD_TESTING "Build the test suite" ON)
option(SILVERMOON_TEST_ENGINE "Also build the engine's unit tests (needs BUILD_TESTING)" ON)

if(BUILD_TESTING)
    enable_testing()
endif()

# Must be decided BEFORE game/ adds the engine: the engine's option() sees this
# cache entry and skips its PROJECT_IS_TOP_LEVEL default. FORCE so it follows
# the options above on every configure.
if(BUILD_TESTING AND SILVERMOON_TEST_ENGINE)
    set(DAUIGI_BUILD_TESTS ON  CACHE BOOL "Build the engine unit tests" FORCE)
else()
    set(DAUIGI_BUILD_TESTS OFF CACHE BOOL "Build the engine unit tests" FORCE)
endif()

add_subdirectory(game)

# One target that builds every test executable.
if(BUILD_TESTING)
    add_custom_target(all_tests)
    foreach(_t run_tests dauigi_engine_tests)
        if(TARGET ${_t})
            add_dependencies(all_tests ${_t})
        endif()
    endforeach()
    unset(_t)
endif()

if(EXISTS "${CMAKE_BINARY_DIR}/compile_commands.json")
    file(COPY "${CMAKE_BINARY_DIR}/compile_commands.json" DESTINATION "${CMAKE_SOURCE_DIR}")
endif()