#pragma once

#include "SDL3/SDL_render.h"
#include "SDL3_ttf/SDL_ttf.h"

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
    
    int init();
    void cleanup();
    void loop();

   private:
    GameEngine() = default;
};