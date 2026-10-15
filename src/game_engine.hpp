#pragma once

#include <memory.h>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <SDL3/SDL_render.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "layers/layers.hpp"
#include "map/map.hpp"

class GameEngine
{
   public:
    static GameEngine& get()
    {
        static GameEngine instance;
        return instance;
    }

    GameEngine(const GameEngine&) = delete;
    void operator=(const GameEngine&) = delete;

    struct
    {
        TTF_Font* pixelify12 = nullptr;
        TTF_Font* pixelify24 = nullptr;
        TTF_Font* pixelify48 = nullptr;
    } fonts;

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    TTF_TextEngine* textEngine = nullptr;
    bool isRunning = false;
    bool isStarted = false;

    void update(double deltaTime);
    void render();
    
    std::int8_t init();
    void cleanup();
    void loop();

    void addLayer(std::unique_ptr<Layer> layer);
    Layer* getLayer(std::int8_t index);
    Layer* getLayer(std::string name);
    inline std::vector<std::unique_ptr<Layer>>& getActiveLayers()
    {
        return m_activeLayers;
    }

   private:
    std::vector<std::unique_ptr<Layer>> m_activeLayers;
    GameEngine() = default;
};