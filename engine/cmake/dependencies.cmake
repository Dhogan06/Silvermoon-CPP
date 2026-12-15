# ==============================================================================
#  DAUIGI DEPENDENCIES (FetchContent)
#  NOTE: FetchContent_Declare() is first-one-wins per name. If a game declares
#  SDL3 (etc.) before adding the engine, the game's declaration is used.
# ==============================================================================
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)  # plain variable: only affects this directory scope

# Translate engine options into SDL's own option names.
set(SDL_AUDIO    ${DAUIGI_SDL_AUDIO}    CACHE BOOL "" FORCE)
set(SDL_VIDEO    ${DAUIGI_SDL_VIDEO}    CACHE BOOL "" FORCE)
set(SDL_RENDER   ${DAUIGI_SDL_RENDER}   CACHE BOOL "" FORCE)
set(SDL_GAMEPAD  ${DAUIGI_SDL_GAMEPAD}  CACHE BOOL "" FORCE)
set(SDL_JOYSTICK ${DAUIGI_SDL_JOYSTICK} CACHE BOOL "" FORCE)
set(SDL_HAPTIC   ${DAUIGI_SDL_HAPTIC}   CACHE BOOL "" FORCE)
set(SDL_CAMERA   ${DAUIGI_SDL_CAMERA}   CACHE BOOL "" FORCE)
set(SDL_SENSOR   ${DAUIGI_SDL_SENSOR}   CACHE BOOL "" FORCE)

# Build the satellite libraries' own bundled dependencies (FreeType, codecs, ...)
# instead of searching the host system, which also keeps cross-compiling working.
set(SDLTTF_VENDORED   ON CACHE BOOL "" FORCE)
set(SDLMIXER_VENDORED ON CACHE BOOL "" FORCE)  # verify the option name in SDL_mixer's CMakeLists

set(JSON_Install    OFF CACHE INTERNAL "")
set(JSON_BuildTests OFF CACHE INTERNAL "")

FetchContent_Declare(SDL3
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL.git"
    GIT_TAG        "${DAUIGI_SDL_VERSION}"
    GIT_SHALLOW    TRUE
    SOURCE_DIR     "${DAUIGI_VENDORED_DIR}/SDL"
    OVERRIDE_FIND_PACKAGE
)
FetchContent_Declare(SDL3_ttf
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL_ttf.git"
    GIT_TAG        "${DAUIGI_SDL_TTF_VERSION}"
    GIT_SHALLOW    TRUE
    SOURCE_DIR     "${DAUIGI_VENDORED_DIR}/SDL_ttf"
    OVERRIDE_FIND_PACKAGE
)
FetchContent_Declare(SDL3_image
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL_image.git"
    GIT_TAG        "${DAUIGI_SDL_IMAGE_VERSION}"
    GIT_SHALLOW    TRUE
    SOURCE_DIR     "${DAUIGI_VENDORED_DIR}/SDL_image"
    OVERRIDE_FIND_PACKAGE
)
FetchContent_Declare(SDL3_mixer
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL_mixer.git"
    GIT_TAG        "${DAUIGI_SDL_MIXER_VERSION}"
    GIT_SHALLOW    TRUE
    SOURCE_DIR     "${DAUIGI_VENDORED_DIR}/SDL_mixer"
    OVERRIDE_FIND_PACKAGE
)
FetchContent_Declare(EnTT
    GIT_REPOSITORY "https://github.com/skypjack/entt.git"
    GIT_TAG        "${DAUIGI_ENTT_VERSION}"
    GIT_SHALLOW    TRUE
    SOURCE_DIR     "${DAUIGI_VENDORED_DIR}/EnTT"
    OVERRIDE_FIND_PACKAGE
)
FetchContent_Declare(nlohmann_json
    GIT_REPOSITORY "https://github.com/nlohmann/json.git"
    GIT_TAG        "${DAUIGI_JSON_VERSION}"
    GIT_SHALLOW    TRUE
    SOURCE_DIR     "${DAUIGI_VENDORED_DIR}/Json"
)

# SDL3 first: the satellite libraries find_package(SDL3) against it.
FetchContent_MakeAvailable(SDL3 SDL3_ttf SDL3_image SDL3_mixer EnTT nlohmann_json)