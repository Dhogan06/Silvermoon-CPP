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

target_link_libraries(Silvermoon PRIVATE Dauigi::Engine)

# --- Windows (MinGW) link settings -------------------------------------------
# ON  = compiler runtime + winpthread linked into the .exe (original behaviour).
# OFF = only libgcc/libstdc++ static; libwinpthread-1.dll is copied instead.
# If the link step fails with -static, try -DSILVERMOON_MINGW_STATIC_RUNTIME=OFF.
option(SILVERMOON_MINGW_STATIC_RUNTIME "Statically link the MinGW runtime" ON)

if(MINGW)
    if(SILVERMOON_MINGW_STATIC_RUNTIME)
        target_link_options(Silvermoon PRIVATE -static -static-libgcc -static-libstdc++)
    else()
        target_link_options(Silvermoon PRIVATE -static-libgcc -static-libstdc++)
    endif()

    # -mwindows hides the console. Keep it in Debug so log output stays visible.
    target_link_options(Silvermoon PRIVATE $<$<NOT:$<CONFIG:Debug>>:-mwindows>)
endif()

# --- Assets ------------------------------------------------------------------
add_custom_command(
    TARGET Silvermoon POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/${ASSETS_DIR_NAME}"
        "$<TARGET_FILE_DIR:Silvermoon>/${ASSETS_DIR_NAME}"
    COMMENT "Copying game assets to the target executable directory..."
)

# --- Windows runtime DLLs ----------------------------------------------------
# Collects every shared library the exe links (SDL3, ttf, image, mixer).
if(MINGW)
    add_custom_command(
        TARGET Silvermoon POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:Silvermoon>
            $<TARGET_FILE_DIR:Silvermoon>
        COMMAND_EXPAND_LISTS
        VERBATIM
        COMMENT "Copying runtime DLLs next to the executable..."
    )

    if(NOT SILVERMOON_MINGW_STATIC_RUNTIME)
        execute_process(
            COMMAND ${CMAKE_CXX_COMPILER} -print-file-name=libwinpthread-1.dll
            OUTPUT_VARIABLE _winpthread
            OUTPUT_STRIP_TRAILING_WHITESPACE
        )
        if(IS_ABSOLUTE "${_winpthread}")
            add_custom_command(
                TARGET Silvermoon POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${_winpthread}" "$<TARGET_FILE_DIR:Silvermoon>"
                VERBATIM
            )
        else()
            message(WARNING "libwinpthread-1.dll not found; copy it by hand.")
        endif()
    endif()
endif()

# --- Automation targets ------------------------------------------------------
if(NOT MINGW)
    add_custom_target(run
        COMMAND "$<TARGET_FILE:Silvermoon>"
        DEPENDS Silvermoon
        WORKING_DIRECTORY "$<TARGET_FILE_DIR:Silvermoon>"
        COMMENT "Launching Silvermoon..."
    )
else()
    find_program(SILVERMOON_WINE NAMES wine64 wine)
    if(SILVERMOON_WINE)
        add_custom_target(run
            COMMAND ${SILVERMOON_WINE} "$<TARGET_FILE:Silvermoon>"
            DEPENDS Silvermoon
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:Silvermoon>"
            COMMENT "Launching Silvermoon through Wine..."
        )
    endif()
endif()

add_custom_target(clean_deep
    COMMAND ${CMAKE_COMMAND} -E remove_recursive "$<TARGET_FILE_DIR:Silvermoon>"
    COMMENT "Deep cleaning target directory, binaries, and assets..."
)

add_custom_target(help_project
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMAND ${CMAKE_COMMAND} -E echo "=== SILVERMOON PROJECT BUILD HELP ==="
    COMMAND ${CMAKE_COMMAND} -E echo "  Build App   : cmake --build . --target Silvermoon"
    COMMAND ${CMAKE_COMMAND} -E echo "  Run App     : cmake --build . --target run (Windows needs Wine)"
    COMMAND ${CMAKE_COMMAND} -E echo "  Deep Clean  : cmake --build . --target clean_deep"
    COMMAND ${CMAKE_COMMAND} -E echo "====================================="
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMENT "Displaying custom project target instructions..."
)