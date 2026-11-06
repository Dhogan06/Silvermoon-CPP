# ==============================================================================
#  SILVERMOON DEPENDENCIES
#  The game's one real dependency is the engine, which brings SDL, SDL_ttf,
#  SDL_image, SDL_mixer and nlohmann_json along with it.
# ==============================================================================

# Tell the engine where to check its dependencies out.
set(DAUIGI_VENDORED_DIR "${SILVERMOON_VENDORED_DIR}" CACHE PATH "" FORCE)

# The engine lives outside this directory, so add_subdirectory() needs an
# explicit binary directory.
add_subdirectory("${SILVERMOON_ENGINE_DIR}" "${PROJECT_BINARY_DIR}/engine")