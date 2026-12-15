#include "layer/tutorial_1.hpp"

#include <iostream>
#include <memory>

#include "entity/component/transform.hpp"
#include "entity/player.hpp"
#include "game_engine.hpp"
#include "handler/layer_handler.hpp"
#include "handler/render_handler.hpp"
#include "util/identity.hpp"

namespace
{
void spawnPlayer(Layer *parentLayer)
{
	GameEngine &ge = GameEngine::get();
	EntityHandler *entityHandler = parentLayer->getEntityHandler();
	RenderHandler *renderHandler = ge.getRenderHandler();

	std::unique_ptr<Player> player = std::make_unique<Player>();
	Transform *playerTransform = player->getComponent<Transform>();
	Rect *playerRect = playerTransform->getRect();
	player->setParentLayer(parentLayer);
	
	auto it = getFirstWithName(entityHandler->begin(), entityHandler->end(), "Link");
	if (it != entityHandler->end()) 
	{
		Entity *link = it->get();
		Transform *linkTransform = link->getComponent<Transform>();
		Rect *linkRect = linkTransform->getRect();
		float x, y;
		x = linkRect->x + linkRect->w / 2 - playerRect->w / 2;
		y = linkRect->y + linkRect->h / 2 - playerRect->h / 2;
		std::cout << x << ":" << y << std::endl;
		playerRect->x = x;
		playerRect->y = y;
	}

	entityHandler->add(std::move(player));
}
}  // namespace

void Tutorial_1::load()
{
	GameEngine &ge = GameEngine::get();
	LayerHandler *lh = ge.getLayerHandler();

	m_map.load();

	auto it = getFirstWithName(lh->begin(), lh->end(), HUD_N);
	lh->enableLayer(it->get());

	spawnPlayer(this);
}

void Tutorial_1::unload()
{
	GameEngine &ge = GameEngine::get();
	LayerHandler *lh = ge.getLayerHandler();

	auto it = getFirstWithName(lh->begin(), lh->end(), "hud");
	lh->disableLayer(it->get());

	m_map.unload();
}

void Tutorial_1::update(double deltaTime) {}

void Tutorial_1::render()
{
	m_map.render();
}