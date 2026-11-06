#include "map/tileset.hpp"

#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>

#include <fstream>
#include <iostream>
#include <nlohmann/detail/macro_scope.hpp>
#include <nlohmann/json.hpp>

#include "game_engine.hpp"

using json = nlohmann::json;

Tileset::Tileset(std::string path, int firstgid)
	: m_path(path), m_firstgid(firstgid)
{
	std::ifstream ifstream(m_path);
	m_tilesetData = json::parse(ifstream).get<mapdata::TilesetData>();
}

void Tileset::load()
{
	SDL_IOStream *iostream = SDL_IOFromFile(m_tilesetData.image.c_str(), "r");
	if (!iostream)
	{
		std::cerr << "Error: Could not load: " << m_tilesetData.image.c_str() << std::endl;
	}
	m_tileset = IMG_LoadTexture_IO(GameEngine::get().getRenderer(), iostream, true);
}

void Tileset::unload()
{
	SDL_DestroyTexture(m_tileset);
}