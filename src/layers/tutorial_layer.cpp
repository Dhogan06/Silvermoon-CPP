#include "SDL3/SDL_video.h"
#include "game_engine.hpp"
#include "layers/tutorial_layer.hpp"
#include "map/map.hpp"

void TutorialLayer::load()
{
    m_map.load();
}

void TutorialLayer::unload()
{
    m_map.unload();
}

void TutorialLayer::update(double deltaTime)
{
}

void TutorialLayer::render()
{
    int w, h;
    SDL_GetWindowSize(GameEngine::get().getWindow(), &w, &h);
    SDL_FRect rect{0, 0, (float)w, (float)h};
	SDL_RenderTexture(
        GameEngine::get().getRenderer(), 
        m_map.getMapTexture(), 
        &rect,
        &rect);   
}