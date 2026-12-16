# Source files of the DauigiEngine target (created in cmake/targets.cmake).
# Paths are relative to THIS directory (src/).
target_sources(DauigiEngine
    PUBLIC
        game_engine.cpp
        layer/layer.cpp
        # Handlers
        handler/asset_handler.cpp
        handler/audio_handler.cpp
        handler/entity_handler.cpp
        handler/keybind_handler.cpp
        handler/layer_handler.cpp
        handler/render_handler.cpp
        # Entity
        entity/entity.cpp
        entity/component/transform.cpp
        entity/component/render.cpp
        # util
        util/audio.cpp
        util/font.cpp
        util/texture.cpp
        util/log.cpp
)