#pragma once

#include <cstdint>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

#include "map/tileset.hpp"
#include "util/rect.hpp"

struct SDL_Texture;
struct Layer;

namespace mapdata
{
struct ObjectData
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
	ObjectData,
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

struct LayerData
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
	std::vector<ObjectData> objects;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	LayerData,
	id,
	name,
	type,
	visible,
	properties,
	width,
	height,
	data,
	objects)

struct TilesetRefData
{
	int firstgid = 1;
	std::string source;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(TilesetRefData, firstgid, source)

struct MapData
{
	int width = 0, height = 0;
	int tilewidth = 0, tileheight = 0;
	nlohmann::json properties = nlohmann::json::object();
	std::vector<LayerData> layers;
	std::vector<TilesetRefData> tilesets;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	MapData,
	width,
	height,
	tilewidth,
	tileheight,
	properties,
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
	void render(Layer *parentLayer);

	inline SDL_Texture *const getMapTexture() { return m_mapTexture; }
	inline const mapdata::MapData &getMapData() const { return m_mapData; }

   private:

	std::string m_path;
	mapdata::MapData m_mapData;
	std::vector<std::unique_ptr<Tileset>> m_tilesets;
	SDL_Texture *m_mapTexture = nullptr;
	mapdata::LayerData m_objectLayer;
};