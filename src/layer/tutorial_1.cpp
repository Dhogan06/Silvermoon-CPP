#include "layer/tutorial_1.hpp"
#include "game_engine.hpp"
#include "layer/hud_layer.hpp"

void Tutorial_1::load()
{
    GameEngine &ge = GameEngine::get();

    m_map.load();

	ge.getLayerHandler()->add(std::make_unique<HUDLayer>());
}

void Tutorial_1::unload()
{
    GameEngine &ge = GameEngine::get();

	ge.getLayerHandler()->remove(ge.getLayerHandler()->getLayer("HUDLayer"));

	m_map.unload();
}

void Tutorial_1::update(double deltaTime)
{

}

void Tutorial_1::render()
{
    m_map.render(this);
}