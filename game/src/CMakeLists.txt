# Source files of the Silvermoon target (created in cmake/targets.cmake).
# Paths are relative to THIS directory (game/src/).
target_sources(Silvermoon
    PRIVATE
        main.cpp
        silvermoon.cpp
        entity/player.cpp
        layer/start_layer.cpp
        layer/tutorial_0.cpp
        layer/hud_layer.cpp
)