# ==============================================================================
#  SILVERMOON GAME CONFIG
#  Engine settings (SDL switches, dependency versions) live in the engine.
# ==============================================================================

# --- Game metadata (build.py reads SILVERMOON_VERSION_STRING from this file) ---
set(SILVERMOON_VERSION_MAJOR 0)
set(SILVERMOON_VERSION_MINOR 2)
set(SILVERMOON_VERSION_PATCH 0)
set(SILVERMOON_VERSION_STRING "0.2.0-beta")
set(SILVERMOON_NAME          "Silvermoon")
set(SILVERMOON_CREATOR       "Dhogan06")

# --- Engine -------------------------------------------------------------------
set(SILVERMOON_ENGINE_DIR "${PROJECT_SOURCE_DIR}/../engine" CACHE PATH
    "Directory containing the Dauigi engine's CMakeLists.txt")

# --- Game-side dependency versions (tests only; the engine owns the rest) -----
set(SILVERMOON_GOOGLETEST_VERSION "v1.18.0" CACHE STRING "GoogleTest git tag")

# --- Paths --------------------------------------------------------------------
set(ASSETS_DIR_NAME "assets")  # folder name, both inside workspace root and next to the binary
# Workspace root on purpose: build.py `clean --all` deletes ./vendored.
set(SILVERMOON_VENDORED_DIR "${CMAKE_SOURCE_DIR}/vendored")

# --- Binary target folder names (used when build.py isn't driving the build) --
set(LINUX_OUTPUT_SUBDIR   "build_linux")
set(WINDOWS_OUTPUT_SUBDIR "build_windows")