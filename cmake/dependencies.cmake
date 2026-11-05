# ==============================================================================
#  SILVERMOON AUTOMATED FETCHCONTENT DEPENDENCIES
# ==============================================================================
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

# Map user configuration toggles to native SDL3 build framework parameters
set(SDL_AUDIO      ${SILVERMOON_SDL_AUDIO}    CACHE BOOL "Enable Audio subsystem" FORCE)
set(SDL_VIDEO      ${SILVERMOON_SDL_VIDEO}    CACHE BOOL "Enable Video subsystem" FORCE)
set(SDL_RENDER     ${SILVERMOON_SDL_RENDER}   CACHE BOOL "Enable 2D Render backend subsystem" FORCE)
set(SDL_GAMEPAD    ${SILVERMOON_SDL_GAMEPAD}  CACHE BOOL "Enable modern controller mapping" FORCE)
set(SDL_JOYSTICK   ${SILVERMOON_SDL_JOYSTICK} CACHE BOOL "Disable raw legacy joysticks" FORCE)
set(SDL_HAPTIC     ${SILVERMOON_SDL_HAPTIC}   CACHE BOOL "Disable controller force feedback/rumble" FORCE)
set(SDL_CAMERA     ${SILVERMOON_SDL_CAMERA}   CACHE BOOL "Disable webcam/camera streaming code" FORCE)
set(SDL_SENSOR     ${SILVERMOON_SDL_SENSOR}   CACHE BOOL "Disable mobile accelerometer/gyro tracking" FORCE)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL.git"
    GIT_TAG        "${SDL_VERSION}"
    OVERRIDE_FIND_PACKAGE
    SOURCE_DIR     "${SOURCE_VENDORED_DIR}/SDL"
)

# Crucial for SDL_ttf: This tells it to build its own bundled dependencies (like FreeType) 
# instead of looking for host system Linux library versions during cross-compilation.
set(SDLTTF_VENDORED ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL3_ttf
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL_ttf.git"
    GIT_TAG        "${SDL_TTF_VERSION}"
    OVERRIDE_FIND_PACKAGE
    SOURCE_DIR     "${SOURCE_VENDORED_DIR}/SDL_ttf"
)

set(SDLMIXER_VENDORED ON CACHE BOOL "" FORCE)   # verify the option names in SDL_mixer's CMakeLists

FetchContent_Declare(
    SDL3_mixer
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL_mixer.git"
    GIT_TAG        "${SDL_MIXER_VERSION}"
    OVERRIDE_FIND_PACKAGE
    SOURCE_DIR     "${SOURCE_VENDORED_DIR}/SDL_mixer"
)
    
FetchContent_Declare(
    SDL3_image
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL_image.git"
    GIT_TAG        "${SDL_IMAGE_VERSION}"
    OVERRIDE_FIND_PACKAGE
    SOURCE_DIR     "${SOURCE_VENDORED_DIR}/SDL_image"
)
    
set(JSON_Install OFF CACHE INTERNAL "")
set(JSON_BuildTests OFF CACHE INTERNAL "")

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY "https://github.com/nlohmann/json.git"
    GIT_TAG        "${JSON_VERSION}"
    GIT_SHALLOW    TRUE
    SOURCE_DIR     "${SOURCE_VENDORED_DIR}/Json"
)



FetchContent_MakeAvailable(SDL3 SDL3_ttf SDL3_image SDL3_mixer nlohmann_json)
