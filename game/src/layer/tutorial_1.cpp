#include "layer/tutorial_1.hpp"

#include <memory>

#include "game_engine.hpp"
#include "handler/layer_handler.hpp"
#include "silvermoon.hpp"
#include "util/identity.hpp"

void Tutorial_1::load()
{
	GameEngine &ge = GameEngine::get();
	LayerHandler *lh = ge.getLayerHandler();

	m_map.load();

	auto it = dauigi::identity::getFirstWithName(lh->begin(), lh->end(), HUD_N);
	lh->enableLayer(it->get());

	std::unique_ptr<Entity> player = std::move(createPlayer(*this));
	getEntityHandler()->add(std::move(player));
}

void Tutorial_1::unload()
{
	GameEngine &ge = GameEngine::get();
	LayerHandler *lh = ge.getLayerHandler();

	auto it = dauigi::identity::getFirstWithName(lh->begin(), lh->end(), "hud");
	lh->disableLayer(it->get());

	m_map.unload();
}

void Tutorial_1::update(double deltaTime) {}

void Tutorial_1::render()
{
	m_map.render();
}