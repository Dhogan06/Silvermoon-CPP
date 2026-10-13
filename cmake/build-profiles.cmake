# ==============================================================================
#  SILVERMOON BUILD PROFILES & COMPILER SCHEDULING
# ==============================================================================

# Fallback cache wrapper option in case you want to override it via CLI (-DSILVERMOON_STATIC=ON)
option(SILVERMOON_STATIC "Link and build all dependencies statically" ${SILVERMOON_STATIC})

if(SILVERMOON_STATIC)
    # Force FetchContent dependencies (SDL3) to build as static libraries
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    
    # Force standard C/C++ runtime libraries to link statically on GCC/Clang/MinGW
    if(NOT MSVC)
        link_libraries(-static -static-libgcc -static-libstdc++)
    endif()
endif()

# Directory paths referencing parameters loaded from project-config.cmake
if(MINGW)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${WINDOWS_OUTPUT_SUBDIR}/$<CONFIGURATION>")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${WINDOWS_OUTPUT_SUBDIR}/$<CONFIGURATION>")
else()
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${LINUX_OUTPUT_SUBDIR}/$<CONFIGURATION>")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${LINUX_OUTPUT_SUBDIR}/$<CONFIGURATION>")
endif()
