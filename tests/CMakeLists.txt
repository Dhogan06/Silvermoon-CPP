# tests/CMakeLists.txt
include(FetchContent)

# 1. Download and expose GoogleTest automatically
FetchContent_Declare(
  googletest
  GIT_REPOSITORY "https://github.com/google/googletest.git"
  GIT_TAG        "${GOOGLE_TEST_VERSION}"
  SOURCE_DIR     "${SOURCE_VENDORED_DIR}/GoogleTests"
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# 2. Define the test executable runner
# We add the test script AND the source files being tested
add_executable(run_tests
    player_test.cpp
    ${CMAKE_SOURCE_DIR}/src/entity/player.cpp
    ${CMAKE_SOURCE_DIR}/src/layers/layers.cpp
)

# 3. Tell the compiler where to look for your game's headers (.h files)
target_include_directories(run_tests PRIVATE 
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_BINARY_DIR}/src
)

# 4. Link against GoogleTest and your SDL3 framework dependencies
target_link_libraries(run_tests PRIVATE 
    gtest_main
    SDL3::SDL3 
    SDL3_ttf::SDL3_ttf
)

# 5. Let CMake discover and map tests automatically for ctest
include(GoogleTest)
gtest_discover_tests(run_tests)
