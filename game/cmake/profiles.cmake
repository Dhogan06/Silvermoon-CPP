# ==============================================================================
#  SILVERMOON BUILD PROFILES
#  Output locations only. Link flags are applied to the Silvermoon target in
#  targets.cmake.
#  This must run BEFORE the engine is added, so SDL's shared libraries also land
#  next to the executable.
# ==============================================================================

if(SILVERMOON_CUSTOM_OUT)
    # build.py passes a path relative to the WORKSPACE root, hence CMAKE_SOURCE_DIR
    # and not PROJECT_SOURCE_DIR. Absolute, so CMake doesn't append it to the
    # current binary directory.
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/${SILVERMOON_CUSTOM_OUT}" CACHE PATH "" FORCE)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/${SILVERMOON_CUSTOM_OUT}" CACHE PATH "" FORCE)
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/${SILVERMOON_CUSTOM_OUT}" CACHE PATH "" FORCE)
else()
    # Fallback for plain `cmake -B build` runs without build.py.
    if(MINGW)
        set(_out "${CMAKE_BINARY_DIR}/${WINDOWS_OUTPUT_SUBDIR}/$<CONFIGURATION>")
    else()
        set(_out "${CMAKE_BINARY_DIR}/${LINUX_OUTPUT_SUBDIR}/$<CONFIGURATION>")
    endif()
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${_out}" CACHE PATH "" FORCE)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${_out}" CACHE PATH "" FORCE)
    unset(_out)
endif()