# ==============================================================================
#  SILVERMOON USER CONFIGURATION PROFILE
# ==============================================================================

# --- Build Modes ---
set(SILVERMOON_STATIC OFF)

# --- Project Source Files (Manual List) ---
set(SILVERMOON_SOURCES
    src/main.cpp
    src/player.cpp
    src/layers.cpp
)

# --- Dependency Versions & Repositories ---
set(SDL_VERSION "release-3.2.0")
set(SDL_REPO    "https://github.com/libsdl-org/SDL.git")

set(SDL_TTF_VERSION "release-3.2.0")
set(SDL_TTF_REPO    "https://github.com/libsdl-org/SDL_ttf.git")

# --- Project Paths & Structures ---
set(ASSETS_DIR_NAME "assets")
# Changed to CMAKE_SOURCE_DIR to keep 'vendored/' out of the cmake folder
set(SOURCE_VENDORED_DIR "${CMAKE_SOURCE_DIR}/vendored")

# --- Binary Target Folder Custom Names ---
set(LINUX_OUTPUT_SUBDIR   "build_linux")
set(WINDOWS_OUTPUT_SUBDIR "build_windows")
