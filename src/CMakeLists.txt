# Define the executable using the exact target name expected by your post-build utilities
# Generate the C++ version header from the template file
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/metadata.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/metadata.hpp
    @ONLY
)

add_executable(Silvermoon
    main.cpp
    game_engine.cpp
    render_handler.cpp
    layer_handler.cpp
    entity_handler.cpp
    entity/entity.cpp
    entity/player.cpp
    layer/start_layer.cpp
    layer/tutorial_0.cpp
    layer/tutorial_1.cpp
    layer/hud_layer.cpp
    map/map.cpp
    map/tileset.cpp
)

# Tell the compiler and clangd where to find your workspace headers
target_include_directories(Silvermoon 
    PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_BINARY_DIR}
)

# Use the exact exported targets provided by SDL3 FetchContent
if(SILVERMOON_STATIC)
    target_link_libraries(Silvermoon 
        PRIVATE 
            SDL3::SDL3-static 
            SDL3_ttf::SDL3_ttf-static
            SDL3_image::SDL3_image-static
            SDL3_mixer::SDL3_mixer-static
            nlohmann_json::nlohmann_json
    )
else()
    target_link_libraries(Silvermoon 
        PRIVATE 
            SDL3::SDL3 
            SDL3_ttf::SDL3_ttf-shared
            SDL3_image::SDL3_image-shared
            SDL3_mixer::SDL3_mixer-shared
            nlohmann_json::nlohmann_json
    )
endif()

# Apply Windows compiler fixes if targeting MinGW cross-compilation
if(MINGW)
    target_link_options(Silvermoon PRIVATE -static -static-libgcc -static-libstdc++)
    target_link_options(Silvermoon PRIVATE -mwindows)
endif()

include(${CMAKE_SOURCE_DIR}/cmake/targets.cmake)
