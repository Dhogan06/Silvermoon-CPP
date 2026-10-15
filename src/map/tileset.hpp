#pragma once

#include <string>

#include <SDL3/SDL_render.h>

#include <nlohmann/detail/macro_scope.hpp>
#include <nlohmann/json.hpp>

namespace tilesetdata
{
struct TilesetData
{
    int columns;
    std::string image;
    int imageHeight;
    int imageWidth;
    int margin;
    std::string name;
    int spaceing;
    int tilecount;
    std::string tiledversion;
    int tileheight;
    int tilewidth;
    std::string type;
    std::string version;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    TilesetData,
    columns,
    image,
    imageHeight,
    imageWidth,
    margin,
    name,
    spaceing,
    tilecount,
    tiledversion,
    tileheight,
    tilewidth,
    type,
    version
)
}  // namespace tilesetdata


class Tileset
{
   public:
    Tileset(std::string path) : m_path(path) {}
    ~Tileset() = default;
    void load();
    void unload();
    inline SDL_Texture* const getTileset()
    {
        return m_tileset;
    }
    inline tilesetdata::TilesetData* const getTilesetData()
    {
        return &m_tilesetData;
    }
   private:
    std::string m_path;
    SDL_Texture* m_tileset;
    tilesetdata::TilesetData m_tilesetData;
};