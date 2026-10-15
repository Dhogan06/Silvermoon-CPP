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
    // m_map.update(deltaTime);
}

void TutorialLayer::render()
{
    // m_map.render();
    SDL_FRect rect1{0, 0, 100, 100};
    SDL_FRect rect2{0, 0, 100, 100};
	SDL_RenderTexture(
        GameEngine::get().renderer, 
        m_map.getMapTexture(), 
        NULL,
        NULL);   
}