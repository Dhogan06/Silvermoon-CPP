include(FetchContent)

FetchContent_Declare(googletest
    GIT_REPOSITORY "https://github.com/google/googletest.git"
    GIT_TAG        "${DAUIGI_GOOGLETEST_VERSION}"
    GIT_SHALLOW    TRUE
    SOURCE_DIR     "${DAUIGI_VENDORED_DIR}/GoogleTests"
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Engine tests only: anything that needs Player etc. belongs to the game's tests.
add_executable(dauigi_engine_tests
    # entity_handler_tests.cpp
    util_tests.cpp
)
target_link_libraries(dauigi_engine_tests PRIVATE Dauigi::Engine GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(dauigi_engine_tests)