# Source files of the DauigiEngine target (created in cmake/targets.cmake).
# Paths are relative to THIS directory (src/).
target_sources(DauigiEngine
    PUBLIC
        game_engine.cpp
        # Handlers
        handler/asset_handler.cpp
        handler/entity_handler.cpp
        handler/keybind_handler.cpp
        handler/layer_handler.cpp
        handler/render_handler.cpp
        # Entity
        entity/entity.cpp
        # Map
        map/map.cpp
        map/tileset.cpp
        # util
        util/font.cpp
        util/texture.cpp
)