# Source files of the Silvermoon target (created in cmake/targets.cmake).
# Paths are relative to THIS directory (game/src/).
target_sources(Silvermoon
    PRIVATE
        main.cpp
        silvermoon.cpp
        # Entities
        entity/component/player_input.cpp
        # entity/component/map_link.cpp
        # Layers
        layer/start_menu.cpp
        layer/tutorial_0.cpp
        layer/tutorial_1.cpp
        # Map
        map/map.cpp
        map/tileset.cpp
)