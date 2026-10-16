#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>

#include <nlohmann/json.hpp>
#include "map/tileset.hpp"
#include "nlohmann/json_fwd.hpp"

#include "map/map.hpp"
#include "game_engine.hpp"

using json = nlohmann::json;

Map::Map(std::string path) : m_path(path)
{
	std::ifstream in(path);
	if (!in)
		throw std::runtime_error("Cannot open: " + path);
	m_mapData = json::parse(in).get<mapdata::TiledMap>();

	m_tilesets = std::make_unique<Tileset>(m_mapData.tilesets[0].source);
}

void drawTileToMap(int tileID, int x, int y, Tileset* tileset)
{
	// if (tileID - 1 < 0) return;
	int tileWidth = tileset->getTilesetData()->tilewidth;
	int tileHeight = tileset->getTilesetData()->tileheight;
	int columns = tileset->getTilesetData()->columns;
	SDL_Texture* texture = tileset->getTileset();
	SDL_FRect srcrect
	{
		(float)((tileID-1) % columns * tileWidth),
		(float)((tileID-1) / columns * tileHeight),
		(float)tileWidth,
		(float)tileHeight
	};
	SDL_FRect dstrect
	{
		(float)x,
		(float)y,
		(float)tileWidth,
		(float)tileHeight,
	};
	SDL_RenderTexture(GameEngine::get().getRenderer(), texture, &srcrect, &dstrect);
}

SDL_Texture *createMap(mapdata::TiledMap tiledMap, Tileset* tileset)
{
	GameEngine &ge = GameEngine::get();
	SDL_Texture *texture;

	auto it = std::find_if(
		tiledMap.layers.begin(),
		tiledMap.layers.end(),
		[](const mapdata::Layer &layer) { return layer.type == "tilelayer"; });

	if (it == tiledMap.layers.end())
		return NULL;

	int mapWidth = it->width;
	int mapHeight = it->height;

	texture = SDL_CreateTexture(
		GameEngine::get().getRenderer(),
		SDL_PIXELFORMAT_UNKNOWN,
		SDL_TEXTUREACCESS_TARGET,
		mapWidth * tileset->getTilesetData()->tilewidth,
		mapHeight * tileset->getTilesetData()->tileheight);

	if (!texture)
	{
		std::cerr << "Failed to create SDL Texture: " << SDL_GetError() << std::endl;
		return NULL;
	}

	SDL_SetRenderTarget(ge.getRenderer(), texture);
	int i = 0;
	for (int tileID : it->data)
	{
		int x = i % mapWidth * tileset->getTilesetData()->tilewidth;
		int y = i / mapWidth * tileset->getTilesetData()->tileheight;

		drawTileToMap(tileID, x, y, tileset);

		i++;
	}

	SDL_SetRenderTarget(ge.getRenderer(), NULL);

	return texture;
}

void Map::load()
{
	m_tilesets->load();
	m_mapTexture = createMap(m_mapData, m_tilesets.get());
}

void Map::unload()
{
	m_tilesets->unload();
	SDL_DestroyTexture(m_mapTexture);
}
