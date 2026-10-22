#pragma once

// #include <SDL3/SDL_render.h>

#include <memory>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>
#include <string>

#include "map/tileset.hpp"

struct SDL_Texture;

// TODO: come up with a better name.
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

class Map
{
   public:
	Map(std::string path);
	~Map() = default;
	void load();
	void unload();
	inline SDL_Texture *const getMapTexture() { return m_mapTexture; }

   private:
	std::string m_path;
	mapdata::TiledMap m_mapData;
	std::unique_ptr<Tileset> m_tilesets;
	SDL_Texture *m_mapTexture;
	void m_createMap();
};