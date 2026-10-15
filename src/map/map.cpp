#include "map/map.hpp"

#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>
#include <vector>

#include "game_engine.hpp"
#include "nlohmann/json_fwd.hpp"

using json = nlohmann::json;

namespace mapdata
{
struct MapObject
{
	int id = 0;
	std::string name;
	std::string type;
	bool point = false;
	bool visible = true;
	float x = 0, y = 0;
	float width = 0, height = 0;
	float rotation = 0;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	MapObject,
	id,
	name,
	type,
	point,
	visible,
	x,
	y,
	width,
	height,
	rotation)

struct Layer
{
	int id = 0;
	std::string name;
	std::string type;  // "tilelayer" or "objectgroup"
	bool visible = true;
	float opacity = 1.0f;
	int x = 0, y = 0;

	// tilelayer only
	int width = 0, height = 0;
	std::vector<std::uint32_t> data;

	// objectgroup only
	std::string draworder;
	std::vector<MapObject> objects;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	Layer,
	id,
	name,
	type,
	visible,
	opacity,
	x,
	y,
	width,
	height,
	data,
	draworder,
	objects)

struct TilesetRef
{
	int firstgid = 1;
	std::string source;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	TilesetRef,
	firstgid,
	source)

struct TiledMap
{
	int width = 0, height = 0;
	int tilewidth = 0, tileheight = 0;
	bool infinite = false;
	std::string orientation;
	std::string renderorder;
	std::vector<Layer> layers;
	std::vector<TilesetRef> tilesets;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	TiledMap,
	width,
	height,
	tilewidth,
	tileheight,
	infinite,
	orientation,
	renderorder,
	layers,
	tilesets)
}  // namespace mapdata

mapdata::TiledMap loadMap(const std::string& path)
{
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Cannot open: " + path);
    return json::parse(in).get<mapdata::TiledMap>();
}

SDL_Texture* createMap(std::string& path)
{
    /*
    Above 7 red
    7 and below blue
    */
	GameEngine &ge = GameEngine::get();
    SDL_Texture* texture;
    mapdata::TiledMap tiledMap;
    tiledMap = loadMap(path);
    
    auto it = std::find_if(tiledMap.layers.begin(), tiledMap.layers.end(), [](const mapdata::Layer& layer)
    {
        return layer.type == "tilelayer";
    });
    
    if (it == tiledMap.layers.end()) return NULL;
    
    int mapWidth = it->width;
    int mapHeight = it->height;

    int mapData[mapHeight][mapWidth];

    int x, y;
    for (int tileID : it->data)
    {
        mapData[x][y] = tileID;
        x++;
        if (x > mapWidth)
        {
            x = 0;
            y++;
            if (y > mapHeight) break;
        }
    }

    texture = SDL_CreateTexture(
	    GameEngine::get().renderer,
	    SDL_PIXELFORMAT_UNKNOWN,
	    SDL_TEXTUREACCESS_TARGET,
	    20*32, 20*32);
    
	if (!texture) {
	    std::cerr << "Failed to create SDL Texture: " << SDL_GetError() << std::endl;
	    return NULL;
	}
    
	SDL_SetRenderTarget(ge.renderer, texture);
	for (int y = 0; y < mapHeight; y++)
	{
	    for (int x = 0; x < mapHeight; x++)
	    {
	        SDL_Color color{0, 0, 255, 255};
	        if (mapData[y][x] > 7)
	        {
	            color = {255, 0, 0, 255};
	        }
	        SDL_FRect rect{(float)x*32, (float)y*32, 32, 32};
	        SDL_SetRenderDrawColor(ge.renderer, color.r, color.g, color.b, color.a);
	        SDL_RenderFillRect(ge.renderer,  &rect);
	    }
	}
	SDL_SetRenderTarget(ge.renderer, NULL);

	// std::string line;
	// while (std::getline(mapFile, line))
	// {
	//     if (line.empty()) continue;
    //
	//     std::vector<int> lineData;
	//     std::stringstream ss(line);
	//     int tileID;
    //
	//     while (ss >> tileID)
	//     {
	//         lineData.push_back(tileID);
	//     }
    //
	//     if (!lineData.empty()) {
	//         mapData.push_back(lineData);
	//     }
	// }
    //
	// if (mapData.empty())
	// {
	//     m_mapTexture = nullptr;
	//     return;
	// }
    //
	
}

void Map::load()
{
    createMap(m_path);
}

void Map::unload()
{
    SDL_DestroyTexture(m_mapTexture);
}

void Map::update(double deltaTime) {}

void Map::render() {}
