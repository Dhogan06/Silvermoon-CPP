#include "SDL3/SDL_video.h"
#include "entity/entity.hpp"
#include "entity/player.hpp"
#include "game_engine.hpp"
#include "layers/tutorial_layer.hpp"
#include <memory>
#include "layers/hud_layer.hpp"
#include "layers/layers.hpp"
#include "map/map.hpp"

Player player(100, 100);

void TutorialLayer::load()
{
    int x, y, w, h;
    SDL_GetWindowSize(GameEngine::get().getWindow(), &w, &h);

    EntityTransform et = player.getTransform();

    x = (float)w/2 - et.w/2;
    y = (float)h/2 - et.h/2;

    GameEngine::get().getRenderHandler()->setRenderReference(&player);
    GameEngine::get().getRenderHandler()->setOffset(x, y);
    GameEngine::get().getLayerHandler()->add(std::make_unique<MapLayer>());
}

void TutorialLayer::unload()
{
    GameEngine::get().getLayerHandler()->remove(GameEngine::get().getLayerHandler()->getLayer("MapLayer"));
}

void TutorialLayer::update(double deltaTime)
{
    player.update(deltaTime);
}

void TutorialLayer::render()
{
    player.render(this);
}