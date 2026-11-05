# ==============================================================================
#  SILVERMOON USER CONFIGURATION PROFILE
# ==============================================================================

# --- Game Metadata ---
set(SILVERMOON_VERSION_MAJOR 0)
set(SILVERMOON_VERSION_MINOR 2)
set(SILVERMOON_VERSION_PATCH 0)
set(SILVERMOON_VERSION_STRING "0.2.0-beta")
set(SILVERMOON_NAME          "Silvermoon")
set(SILVERMOON_CREATOR       "Dhogan06")

# --- Build Modes ---
set(SILVERMOON_STATIC OFF)

# --- SDL3 Engine Core Subsystem Switches ---
set(SILVERMOON_SDL_AUDIO    ON)
set(SILVERMOON_SDL_VIDEO    ON)
set(SILVERMOON_SDL_RENDER   ON)
set(SILVERMOON_SDL_GAMEPAD  OFF)
set(SILVERMOON_SDL_JOYSTICK OFF)
set(SILVERMOON_SDL_HAPTIC   OFF)
set(SILVERMOON_SDL_CAMERA   OFF)
set(SILVERMOON_SDL_SENSOR   OFF)

# --- Dependency Versions ---
set(SDL_VERSION         "release-3.4.0")
set(SDL_TTF_VERSION     "release-3.2.0")
set(SDL_IMAGE_VERSION   "release-3.2.0")
set(SDL_MIXER_VERSION   "release-3.2.0")
set(GOOGLE_TEST_VERSION "v1.18.0")
set(JSON_VERSION        "v3.12.0")

# --- Project Paths & Structures ---
set(ASSETS_DIR_NAME     "assets")
set(SOURCE_VENDORED_DIR "${CMAKE_SOURCE_DIR}/vendored")

# --- Binary Target Folder Custom Names ---
set(LINUX_OUTPUT_SUBDIR   "build_linux")
set(WINDOWS_OUTPUT_SUBDIR "build_windows")
