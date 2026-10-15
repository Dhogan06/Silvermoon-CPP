#pragma once

#include <string>
#include "SDL3/SDL_render.h"

class Map
{
   public:
    Map(std::string path) : m_path(path){}
    ~Map() = default;
    void load();
    void unload();
    void update(double deltaTime);
    void render();
    inline SDL_Texture* const getMapTexture()
    {
        return m_mapTexture;
    }
   private:
    std::string& m_path;
    SDL_Texture* m_mapTexture;
    void m_createMap();
};