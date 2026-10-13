# ==============================================================================
#  SILVERMOON POST-BUILD ENGINE & TERMINAL UTILITIES
# ==============================================================================

# 1. Assets Copying Engine
add_custom_command(
    TARGET Silvermoon POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/${ASSETS_DIR_NAME}"
        "$<TARGET_FILE_DIR:Silvermoon>/${ASSETS_DIR_NAME}"
    COMMENT "Copying game assets to the target executable directory..."
)

# 2. Windows-Specific Dependency Gathering (Simplified Logic)
# We use a standard IF check here instead of generator expressions to avoid shell syntax errors.
if(MINGW AND NOT SILVERMOON_STATIC)
    add_custom_command(
        TARGET Silvermoon POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3>
            $<TARGET_FILE_DIR:Silvermoon>/$<TARGET_FILE_NAME:SDL3::SDL3>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3_ttf::SDL3_ttf>
            $<TARGET_FILE_DIR:Silvermoon>/$<TARGET_FILE_NAME:SDL3_ttf::SDL3_ttf>
        COMMENT "Gathering runtime DLL files into Windows target bundle structure..."
    )
endif()

# 3. Automation: Run Target
if(NOT MINGW)
    add_custom_target(run
        COMMAND "$<TARGET_FILE:Silvermoon>"
        DEPENDS Silvermoon
        COMMENT "Launching Silvermoon..."
    )
endif()

# 4. Automation: Clean Deep Target
add_custom_target(clean_deep
    COMMAND ${CMAKE_COMMAND} -E remove_recursive "$<TARGET_FILE_DIR:Silvermoon>"
    COMMENT "Deep cleaning target directory, binaries, and assets..."
)

# 5. Automation: Documentation Help Target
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
