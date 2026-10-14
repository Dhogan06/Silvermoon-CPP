cmake_minimum_required(VERSION 3.5)
project(Silvermoon)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- 1. Load User Configurations (Updated path) ---
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cmake/project-config.cmake")
    include(cmake/project-config.cmake)
else()
    message(FATAL_ERROR "Configuration file 'cmake/project-config.cmake' missing!")
endif()

# Force compilation database generation for kylin-clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- 2. Load Build Configuration Modules ---
include(cmake/build-profiles.cmake)

# --- 3. Gather Dependencies via FetchContent ---
include(cmake/dependencies.cmake)

# --- 4. Descend into Project Directories ---
# This transfers target generation logic down into your 'src' folder
add_subdirectory(src)

# --- 5. Mount Testing Suite ---
option(BUILD_TESTING "Build the test suite" ON)
if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()

# --- 6. Mount Script Utilities & Hooks ---
# include(cmake/targets.cmake)

# --- 7. Post-Configure Automation Hook ---
# Moving this to the very bottom ensures the file actually exists before we copy it
if(EXISTS "${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json")
    file(COPY "${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json" DESTINATION "${CMAKE_SOURCE_DIR}")
endif()
