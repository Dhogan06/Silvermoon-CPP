#pragma once

#include <memory>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>
#include <string>

#include "layer/layer.hpp"
#include "map/tileset.hpp"

struct SDL_Texture;

namespace tsmd
{
struct MapObject
{
	int id = 0;
	std::string name;
	std::string type;
	bool point = false;
	float x = 0, y = 0;
	float width = 0, height = 0;
	float rotation = 0;
	nlohmann::json properties = nlohmann::json::object();
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	MapObject,
	id,
	name,
	type,
	point,
	x,
	y,
	width,
	height,
	rotation,
	properties)

struct Layer
{
	int id = 0;
	std::string name;
	std::string type;  // "tilelayer" or "objectgroup"
	bool visible = true;
	nlohmann::json properties = nlohmann::json::object();

	// tilelayer only
	int width = 0, height = 0;
	std::vector<std::uint32_t> data;

	// objectgroup only
	std::vector<MapObject> objects;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	Layer,
	id,
	name,
	type,
	visible,
	properties,
	width,
	height,
	data,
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
	nlohmann::json properties = nlohmann::json::object();
	std::vector<Layer> layers;
	std::vector<TilesetRef> tilesets;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	TiledMap,
	width,
	height,
	tilewidth,
	tileheight,
	properties,
	layers,
	tilesets)
}  // namespace tsmd = tile set map data

class Map
{
   public:
	Map(std::string path);
	~Map() = default;
	void load();
	void unload();
	void render(Layer *parentLayer);
	inline SDL_Texture *const getMapTexture() { return m_mapTexture; }
	inline tsmd::TiledMap *const getMapData() { return &m_mapData; }
	inline tsmd::Layer *const getObjectLayer() { return &m_objectLayer; }

   private:
	std::string m_path;
	tsmd::TiledMap m_mapData;
	std::vector<std::unique_ptr<Tileset>> m_tilesets;
	tsmd::Layer m_objectLayer;
	SDL_Texture *m_mapTexture;
};