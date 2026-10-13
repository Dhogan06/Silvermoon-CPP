# ==============================================================================
#  SILVERMOON BUILD PROFILES & COMPILER SCHEDULING
# ==============================================================================

# Fallback cache wrapper option in case you want to override it via CLI (-DSILVERMOON_STATIC=ON)
option(SILVERMOON_STATIC "Link and build all dependencies statically" ${SILVERMOON_STATIC})

if(SILVERMOON_STATIC)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    
    if(NOT MSVC)
        link_libraries(-static -static-libgcc -static-libstdc++)
    endif()
endif()

# Directory paths referencing constraints passed dynamically from python build script
if(SILVERMOON_CUSTOM_OUT)
    # FORCE ABSOLUTE PATH BY PREPENDING ${CMAKE_SOURCE_DIR}/
    # This prevents CMake from appending the path to build/cache/linux_debug/src/
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/${SILVERMOON_CUSTOM_OUT}" CACHE PATH "Runtime output directory" FORCE)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/${SILVERMOON_CUSTOM_OUT}" CACHE PATH "Library output directory" FORCE)
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/${SILVERMOON_CUSTOM_OUT}" CACHE PATH "Archive output directory" FORCE)
else()
    # Default fallback path tracking rules for raw direct terminal cmake configs
    if(MINGW)
        set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${WINDOWS_OUTPUT_SUBDIR}/$<CONFIGURATION>" CACHE PATH "" FORCE)
        set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${WINDOWS_OUTPUT_SUBDIR}/$<CONFIGURATION>" CACHE PATH "" FORCE)
    else()
        set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${LINUX_OUTPUT_SUBDIR}/$<CONFIGURATION>" CACHE PATH "" FORCE)
        set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${LINUX_OUTPUT_SUBDIR}/$<CONFIGURATION>" CACHE PATH "" FORCE)
    endif()
endif()
