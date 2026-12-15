#pragma once

#include <cstdint>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

#include "map/tileset.hpp"
#include "util/types.hpp"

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
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	TilesetRefData,
	firstgid,
	source)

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

enum ObjectLayerType
{
	// TODO: Temp names. Change to something more meaningful.
	// Data that tells the engine how to connect levels, zones, spawns, etc.
	LevelData,
	// Visual Objects that arent tiles.
	MapObjects
};

struct ObjectLayer
{
	ObjectLayerType type;
	std::vector<mapdata::ObjectData> objects;
};

class Map
{
   public:
	Map(std::string path, Layer *parentLayer);
	~Map() = default;
	void load();
	void unload();
	void render();

	inline AssetID const getMapTextureID() { return m_mapTextureID; }
	inline const mapdata::MapData &getMapData() const { return m_mapData; }

   private:
	std::string m_path = "";
	mapdata::MapData m_mapData;
	std::vector<std::unique_ptr<Tileset>> m_tilesets;
	Layer *m_parentLayer = nullptr;
	AssetID m_mapTextureID = 0;
	ObjectLayer m_objectLayer;
};