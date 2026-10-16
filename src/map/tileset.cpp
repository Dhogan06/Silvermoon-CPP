#include <fstream>

#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_render.h>

#include <nlohmann/detail/macro_scope.hpp>
#include <nlohmann/json.hpp>

#include "game_engine.hpp"
#include "map/tileset.hpp"

using json = nlohmann::json;

void Tileset::load()
{
    std::ifstream ifstream(m_path);
    m_tilesetData = json::parse(ifstream).get<tilesetdata::TilesetData>();
	SDL_IOStream *iostream = SDL_IOFromFile(m_tilesetData.image.c_str(), "r");
	m_tileset = IMG_LoadTexture_IO(GameEngine::get().getRenderer(), iostream, true);
}

void Tileset::unload() 
{
    SDL_DestroyTexture(m_tileset);
}