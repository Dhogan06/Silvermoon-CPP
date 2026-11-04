#pragma once

#include <nlohmann/detail/macro_scope.hpp>
#include <nlohmann/json.hpp>
#include <string>

struct SDL_Texture;

namespace tsmd
{
struct TilesetData
{
	std::string name;
	std::string image;
	int imageWidth;
	int imageHeight;
	int tilewidth;
	int tileheight;
	int columns;
	int tilecount;
	int margin;
	int spacing;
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
	spacing)
}  // namespace tsmd

class Tileset
{
   public:
	Tileset(
		std::string path,
		int firstgid);
	~Tileset() = default;

	void load();
	void unload();

	inline SDL_Texture *const getTileset() { return m_tileset; }
	inline tsmd::TilesetData *const getTilesetData() { return &m_tilesetData; }
	inline int const getFirstGID() { return m_firstgid; }

   private:
	int m_firstgid;
	std::string m_path;
	SDL_Texture *m_tileset;
	tsmd::TilesetData m_tilesetData;
};