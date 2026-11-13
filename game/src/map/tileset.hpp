#pragma once

#include <nlohmann/json.hpp>
#include <string>
#include <vector>

using TilesetID = uint32_t;

struct SDL_Texture;

namespace mapdata
{
struct CollisionData
{
	float x = 0, y = 0;
	float width = 0, height = 0;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CollisionData, x, y, width, height)

struct TileData
{
	int id = 0;
	nlohmann::json properties = nlohmann::json::object();
	std::vector<CollisionData> collision;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(TileData, id, properties, collision)

struct TilesetData
{
	std::string name;
	std::string image;
	int imageWidth = 0;
	int imageHeight = 0;
	int tilewidth = 0;
	int tileheight = 0;
	int columns = 0;
	int tilecount = 0;
	int margin = 0;
	int spacing = 0;
	nlohmann::json properties = nlohmann::json::object();
	std::vector<TileData> tiles;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	TilesetData,
	name,
	image,
	imageWidth,
	imageHeight,
	tilewidth,
	tileheight,
	columns,
	tilecount,
	margin,
	spacing,
	properties,
	tiles)
}  // namespace mapdata

class Tileset
{
   public:
	Tileset(
		std::string path,
		int firstgid);
	~Tileset() = default;

	void load();
	void unload();

	inline int const getFirstGID() { return m_firstgid; }
	inline mapdata::TilesetData *const getTilesetData() { return &m_tilesetData; }
	inline TilesetID const getTilesetID() { return m_tilesetID; }

   private:
	int m_firstgid = 0;
	std::string m_path = NULL;
	TilesetID m_tilesetID = 0;
	mapdata::TilesetData m_tilesetData;
};