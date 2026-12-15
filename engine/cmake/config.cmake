# ==============================================================================
#  DAUIGI ENGINE CONFIG
#  Defaults only. A consuming project can override any cache variable with
#  -D on the command line, or with set(<VAR> <value> CACHE <TYPE> "" FORCE)
#  before add_subdirectory(engine).
# ==============================================================================

# --- Engine version -----------------------------------------------------------
# The number itself lives in project(... VERSION x.y.z) in the root
# CMakeLists.txt; CMake derives DauigiEngine_VERSION_{MAJOR,MINOR,PATCH} from it.
# project() only accepts digits, so a pre-release tag is kept here.
set(DAUIGI_VERSION_SUFFIX "-alpha")

# --- Dependency versions (git tags) ------------------------------------------
set(DAUIGI_SDL_VERSION        "release-3.4.0" CACHE STRING "SDL3 git tag")
set(DAUIGI_SDL_TTF_VERSION    "release-3.2.0" CACHE STRING "SDL3_ttf git tag")
set(DAUIGI_SDL_IMAGE_VERSION  "release-3.2.0" CACHE STRING "SDL3_image git tag")
set(DAUIGI_SDL_MIXER_VERSION  "release-3.2.0" CACHE STRING "SDL3_mixer git tag")
set(DAUIGI_ENTT_VERSION       "v4.0.0"        CACHE STRING "ENTT git tag")
set(DAUIGI_JSON_VERSION       "v3.12.0"       CACHE STRING "nlohmann/json git tag")
set(DAUIGI_GOOGLETEST_VERSION "v1.18.0"       CACHE STRING "GoogleTest git tag (tests only)")

# --- SDL subsystem switches ---------------------------------------------------
option(DAUIGI_SDL_AUDIO    "Build SDL's audio subsystem"      ON)
option(DAUIGI_SDL_VIDEO    "Build SDL's video subsystem"      ON)
option(DAUIGI_SDL_RENDER   "Build SDL's 2D render subsystem"  ON)
option(DAUIGI_SDL_GAMEPAD  "Build SDL's gamepad subsystem"    OFF)
option(DAUIGI_SDL_JOYSTICK "Build SDL's joystick subsystem"   OFF)
option(DAUIGI_SDL_HAPTIC   "Build SDL's haptic subsystem"     OFF)
option(DAUIGI_SDL_CAMERA   "Build SDL's camera subsystem"     OFF)
option(DAUIGI_SDL_SENSOR   "Build SDL's sensor subsystem"     OFF)

# --- EnTT Options ------------------------------------------------------------
option(ENTT_INSTALL        "Install EnTT"                     ON)

# --- Where fetched dependencies are checked out ------------------------------
set(DAUIGI_VENDORED_DIR "${PROJECT_SOURCE_DIR}/vendored" CACHE PATH
    "Directory FetchContent checks dependencies out into")