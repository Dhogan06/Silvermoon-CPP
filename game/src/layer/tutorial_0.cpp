#include "layer/tutorial_0.hpp"

#include <SDL3/SDL_render.h>

#include <iostream>
#include <memory>

#include "entity/component/transform.hpp"
#include "entity/player.hpp"
#include "game_engine.hpp"
#include "layer/hud_layer.hpp"
#include "map/map.hpp"

void spawnPlayer(
	Layer *parentLayer,
	float x,
	float y)
{
	GameEngine &ge = GameEngine::get();
	ge.getEntityHandler()->add(std::make_unique<Player>());

	Player *player = (Player*)ge.getEntityHandler()->get("player");

	Transform *playerTransform = player->getComponent<Transform>();
	Rect *rect = playerTransform->getRect();
	Rect newRect{x, y, rect->w, rect->h};
	playerTransform->setRect(newRect);

	player->setParentLayer(parentLayer);
}

void Tutorial_0::load()
{
	GameEngine &ge = GameEngine::get();

	m_map.load();

	float w, h;
	SDL_GetTextureSize(m_map.getMapTexture(), &w, &h);
	ge.setWorldBounds(0, 0, w, h);
	{
		// auto it = std::find_if(m_map.getObjectLayer()->objects.begin(), m_map.getObjectLayer()->objects.end(), [](const tsmd::MapObject& object)
		// {
		// 	bool a = object.name == "Player Spawn";
		// 	std::cout << a << std::endl;
		// 	return a;
		// });
		// int x = it->x, y = it->y;
		// spawnPlayer(this, x, y);
		spawnPlayer(this, 0, 0);
	}
	ge.getLayerHandler()->add(std::make_unique<HUDLayer>());
}

void Tutorial_0::unload()
{
	GameEngine &ge = GameEngine::get();

	ge.getLayerHandler()->remove(ge.getLayerHandler()->getLayer("HUDLayer"));
	m_map.unload();
}

void Tutorial_0::update(double deltaTime) {}

void Tutorial_0::render()
{
	m_map.render(this);
}