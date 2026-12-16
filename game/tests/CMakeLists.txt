if(NOT TARGET GTest::gtest_main)
    include(FetchContent)
    FetchContent_Declare(googletest
        GIT_REPOSITORY "https://github.com/google/googletest.git"
        GIT_TAG        "${SILVERMOON_GOOGLETEST_VERSION}"
        GIT_SHALLOW    TRUE
        SOURCE_DIR     "${SILVERMOON_VENDORED_DIR}/GoogleTests"
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(run_tests
)
target_include_directories(run_tests PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(run_tests PRIVATE Dauigi::Engine GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)