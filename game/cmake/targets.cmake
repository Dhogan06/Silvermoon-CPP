# ==============================================================================
#  SILVERMOON EXECUTABLE TARGET + POST-BUILD UTILITIES
#  Source files are attached from src/CMakeLists.txt.
#  This file is include()d from game/CMakeLists.txt, so the post-build commands
#  below are in the same directory that creates the target, as CMake requires.
# ==============================================================================

# --- 1. The target -----------------------------------------------------------
configure_file(
    ${CMAKE_CURRENT_LIST_DIR}/metadata.hpp.in
    ${PROJECT_BINARY_DIR}/generated/metadata.hpp
    @ONLY
)

add_executable(Silvermoon)

target_include_directories(Silvermoon
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
        ${PROJECT_BINARY_DIR}/generated
)

# SDL, SDL_ttf, SDL_image, SDL_mixer, json and C++20 all arrive through the engine.
target_link_libraries(Silvermoon PRIVATE Dauigi::Engine)

# Link flags belong to the executable, not to the libraries. On MinGW these link
# the compiler runtime (libgcc, libstdc++, winpthread) into the .exe so only SDL's
# DLLs need to be shipped next to it.
if(MINGW)
    target_link_options(Silvermoon PRIVATE -static -static-libgcc -static-libstdc++ -mwindows)
endif()

# --- 2. Assets copying -------------------------------------------------------
add_custom_command(
    TARGET Silvermoon POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/${ASSETS_DIR_NAME}"
        "$<TARGET_FILE_DIR:Silvermoon>/${ASSETS_DIR_NAME}"
    COMMENT "Copying game assets to the target executable directory..."
)

# --- 3. Windows runtime DLLs -------------------------------------------------
# TODO: SDL3_image and SDL3_mixer are not copied here yet.
if(MINGW)
    add_custom_command(
        TARGET Silvermoon POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3>
            $<TARGET_FILE_DIR:Silvermoon>/$<TARGET_FILE_NAME:SDL3::SDL3>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3_ttf::SDL3_ttf-shared>
            $<TARGET_FILE_DIR:Silvermoon>/$<TARGET_FILE_NAME:SDL3_ttf::SDL3_ttf-shared>
        COMMENT "Gathering runtime DLL files into Windows target bundle structure..."
    )
endif()

# --- 4. Automation targets ---------------------------------------------------
if(NOT MINGW)
    add_custom_target(run
        COMMAND "$<TARGET_FILE:Silvermoon>"
        DEPENDS Silvermoon
        WORKING_DIRECTORY "$<TARGET_FILE_DIR:Silvermoon>"
        COMMENT "Launching Silvermoon..."
    )
endif()

add_custom_target(clean_deep
    COMMAND ${CMAKE_COMMAND} -E remove_recursive "$<TARGET_FILE_DIR:Silvermoon>"
    COMMENT "Deep cleaning target directory, binaries, and assets..."
)

add_custom_target(help_project
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMAND ${CMAKE_COMMAND} -E echo "=== SILVERMOON PROJECT BUILD HELP ==="
    COMMAND ${CMAKE_COMMAND} -E echo "  Build App   : cmake --build . --target Silvermoon"
    COMMAND ${CMAKE_COMMAND} -E echo "  Run App     : cmake --build . --target run (Linux native only)"
    COMMAND ${CMAKE_COMMAND} -E echo "  Deep Clean  : cmake --build . --target clean_deep"
    COMMAND ${CMAKE_COMMAND} -E echo "====================================="
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMENT "Displaying custom project target instructions..."
)