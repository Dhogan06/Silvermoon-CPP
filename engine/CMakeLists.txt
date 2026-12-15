cmake_minimum_required(VERSION 3.21)  # 3.21 gives us PROJECT_IS_TOP_LEVEL

project(DauigiEngine
    VERSION     0.1.0
    DESCRIPTION "Dauigi 2D game engine"
    LANGUAGES   CXX
)

# Some dependencies still declare a very old cmake_minimum_required(), which
# CMake 4.x rejects. This is a plain variable, so it only applies to this
# directory and below -- it never leaks into a project that consumes the engine.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# Tests are only built when the engine is the top-level project, not when a
# game pulls it in with add_subdirectory().
option(DAUIGI_BUILD_TESTS "Build the engine unit tests" ${PROJECT_IS_TOP_LEVEL})
# option(DAUIGI_BUILD_TESTS "Build the engine unit tests" ON)


include(${CMAKE_CURRENT_LIST_DIR}/cmake/config.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/cmake/dependencies.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/cmake/targets.cmake)

# The DauigiEngine target now exists; src/ attaches its source files to it.
add_subdirectory(src)

if(DAUIGI_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()