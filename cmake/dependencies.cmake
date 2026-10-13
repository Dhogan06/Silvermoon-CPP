# ==============================================================================
#  SILVERMOON AUTOMATED FETCHCONTENT DEPENDENCIES
# ==============================================================================
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY "${SDL_REPO}"
    GIT_TAG        "${SDL_VERSION}"
    OVERRIDE_FIND_PACKAGE
    SOURCE_DIR     "${SOURCE_VENDORED_DIR}/SDL"
)

# Crucial for SDL_ttf: This tells it to build its own bundled dependencies (like FreeType) 
# instead of looking for host system Linux library versions during cross-compilation.
set(SDLTTF_VENDORED ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL3_ttf
    GIT_REPOSITORY "${SDL_TTF_REPO}"
    GIT_TAG        "${SDL_TTF_VERSION}"
    OVERRIDE_FIND_PACKAGE
    SOURCE_DIR     "${SOURCE_VENDORED_DIR}/SDL_ttf"
)

FetchContent_MakeAvailable(SDL3 SDL3_ttf)
