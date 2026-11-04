#include "map/map.hpp"

#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <memory>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>
#include <stdexcept>
#include <string>
#include <vector>

#include "SDL3/SDL_error.h"
#include "game_engine.hpp"
#include "map/tileset.hpp"

using json = nlohmann::json;

Map::Map(std::string path)
	: m_path(path)
{
	std::ifstream in(path);
	if (!in) throw std::runtime_error("Cannot open: " + path);
	m_mapData = json::parse(in).get<tsmd::TiledMap>();

	for (tsmd::TilesetRef &tilesetRef : m_mapData.tilesets)
	{
		m_tilesets.push_back(std::make_unique<Tileset>(tilesetRef.source, tilesetRef.firstgid));
	}
}

void drawTileToMap(
	int tileID,
	int x,
	int y,
	std::vector<std::unique_ptr<Tileset>> *tilesets)
{
	if (tileID - 1 < 0) return;

	auto it = std::find_if(tilesets->begin(), tilesets->end(), [tileID](const std::unique_ptr<Tileset>& tilesetA)
	{
		return tileID >= tilesetA->getFirstGID() && tileID < tilesetA->getFirstGID() + tilesetA->getTilesetData()->tilecount;
	});

	int tileWidth = it->get()->getTilesetData()->tilewidth;
	int tileHeight = it->get()->getTilesetData()->tileheight;
	int columns = it->get()->getTilesetData()->columns;
	int firstgid = it->get()->getFirstGID();
	SDL_Texture *texture = it->get()->getTileset();

	SDL_FRect srcrect{ (float)((tileID - firstgid) % columns * tileWidth),
					   (float)((tileID - firstgid) / columns * tileHeight),
					   (float)tileWidth,
					   (float)tileHeight };
	SDL_FRect dstrect{
		(float)x,
		(float)y,
		(float)tileWidth,
		(float)tileHeight,
	};
	SDL_RenderTexture(GameEngine::get().getRenderer(), texture, &srcrect, &dstrect);
}

SDL_Texture *processStaticLayer(tsmd::Layer *layer, std::vector<std::unique_ptr<Tileset>> *tilesets)
{
	GameEngine &ge = GameEngine::get();

	int mapWidth = layer->width;
	int mapHeight = layer->height;
	int tileWidth = tilesets->at(0)->getTilesetData()->tilewidth;
	int tileHeight = tilesets->at(0)->getTilesetData()->tileheight;
	SDL_Texture *texture = SDL_CreateTexture(
		ge.getRenderer(),
		SDL_PIXELFORMAT_UNKNOWN,
		SDL_TEXTUREACCESS_TARGET,
		layer->width * tileWidth,
		layer->height * tileHeight);
	
	if (!texture)
	{
		std::cerr << "Error: could not create texture: " << SDL_GetError() << std::endl;
		return nullptr;
	}

	SDL_SetRenderTarget(ge.getRenderer(), texture);

	int i = 0;
	for (int tileID : layer->data)
	{
		int x = i % mapWidth * tileWidth;
		int y = i / mapWidth * tileHeight;

		drawTileToMap(tileID, x, y, tilesets);

		i++;
	}

	SDL_SetRenderTarget(ge.getRenderer(), NULL);
	
	return texture;
}

SDL_Texture *proccessDynamicLayer(tsmd::Layer *layer, std::vector<std::unique_ptr<Tileset>> *tilesets)
{
	return nullptr;
	GameEngine &ge = GameEngine::get();
	SDL_Texture *texture;
}

SDL_Texture *processObjectLayer(tsmd::Layer *layer, std::vector<std::unique_ptr<Tileset>> *tilesets)
{
	return nullptr;
	GameEngine &ge = GameEngine::get();
	SDL_Texture *texture;
}

SDL_Texture *createMap(
	tsmd::TiledMap *tiledMap,
	std::vector<std::unique_ptr<Tileset>> *tilesets)
{
	GameEngine &ge = GameEngine::get();
	std::vector<SDL_Texture *> textures;

	for (tsmd::Layer &layer : tiledMap->layers)
	{
		std::string layerType = layer.properties.value("Layer Type", "static");
		if (layerType == "static") textures.push_back(processStaticLayer(&layer, tilesets));
		else if (layerType == "dynamic") textures.push_back(proccessDynamicLayer(&layer, tilesets));
		else if (layerType == "object") textures.push_back(processObjectLayer(&layer, tilesets));
	}

	float w, h;
	SDL_GetTextureSize(textures.at(0), &w, &h);
	SDL_Texture *texture = SDL_CreateTexture(ge.getRenderer(), SDL_PIXELFORMAT_UNKNOWN, SDL_TEXTUREACCESS_TARGET, w, h);
	SDL_SetRenderTarget(ge.getRenderer(), texture);
	for (SDL_Texture * texture : textures)
	{
		SDL_RenderTexture(ge.getRenderer(), texture, NULL, NULL);
		SDL_DestroyTexture(texture);
	}
	SDL_SetRenderTarget(ge.getRenderer(), NULL);

	return texture;
}

void Map::load()
{
	for (std::unique_ptr<Tileset> &tileset : m_tilesets)
	{
		tileset->load();
	}
	m_mapTexture = createMap(&m_mapData, &m_tilesets);
}

void Map::unload()
{
	SDL_DestroyTexture(m_mapTexture);
	for (std::unique_ptr<Tileset> &tileset : m_tilesets)
	{
		tileset->unload();
	}
}
