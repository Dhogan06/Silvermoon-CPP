#include "layer/hud_layer.hpp"
#include "SDL3/SDL_pixels.h"
#include "game_engine.hpp"

int health = 65;
int max_health = 100;

void HUDLayer::load() {}

void HUDLayer::unload() {}

void HUDLayer::update(double deltaTime) {}

void HUDLayer::render() 
{
    GameEngine &ge = GameEngine::get();
    {
        RenderHandler::RenderJob job;
        job.x = 50;
        job.y = 50;
        job.w = 200;
        job.h = 32;
        job.sprite = SDL_Color{255, 0, 0, 255};
        job.parentLayer = this;
        job.zIndexOffset = 1;
        ge.getRenderHandler()->registerJob(job);
    }
    {
        RenderHandler::RenderJob job;
        job.x = 50;
        job.y = 50;
        job.w = (float)200 * health / max_health;
        job.h = 32;
        job.sprite = SDL_Color{0, 255, 0, 255};
        job.parentLayer = this;
        job.zIndexOffset = 2;
        ge.getRenderHandler()->registerJob(job);
    }
}