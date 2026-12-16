set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

set(_triple x86_64-w64-mingw32)

# Prefer the "-posix" variant (full C++ threading support), fall back to the default.
find_program(_mingw_cc  NAMES ${_triple}-gcc-posix ${_triple}-gcc   REQUIRED)
find_program(_mingw_cxx NAMES ${_triple}-g++-posix ${_triple}-g++   REQUIRED)
find_program(_mingw_rc  NAMES ${_triple}-windres                    REQUIRED)

set(CMAKE_C_COMPILER   ${_mingw_cc})
set(CMAKE_CXX_COMPILER ${_mingw_cxx})
set(CMAKE_RC_COMPILER  ${_mingw_rc})

set(CMAKE_FIND_ROOT_PATH /usr/${_triple})
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)