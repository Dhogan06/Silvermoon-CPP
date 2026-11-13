#include "layer/tutorial_0.hpp"

#include <iostream>
#include <memory>

#include "entity/component/transform.hpp"
#include "entity/map_object.hpp"
#include "entity/player.hpp"
#include "game_engine.hpp"
#include "layer/hud.hpp"
#include "util/texture.hpp"
#include "util/vector2.hpp"

Vector2 getPlayerSpawn()
{
	Vector2 vec2;
	GameEngine &ge = GameEngine::get();
	Entity *mapObj = ge.getEntityHandler()->getFirstWithName("Player Spawn");
	Transform *mapTransform = mapObj->getComponent<Transform>();
	std::cout << mapTransform->getRect()->x << ":" << mapTransform->getRect()->y << std::endl;
	vec2.x = mapTransform->getRect()->x;
	vec2.y = mapTransform->getRect()->y;
	return vec2;
}

void spawnPlayer(
	Layer *parentLayer)
{
	GameEngine &ge = GameEngine::get();
	
	std::unique_ptr<Player> player = std::make_unique<Player>();
	
	Transform *playerTransform = player->getComponent<Transform>();

	Rect *rect = playerTransform->getRect();

	Vector2 playerSpawn = getPlayerSpawn();

	Rect newRect{playerSpawn.x, playerSpawn.y, rect->w, rect->h };
	
	playerTransform->setRect(newRect);
	
	player->setParentLayer(parentLayer);
	
	ge.getEntityHandler()->add(std::move(player));
}

void Tutorial_0::load()
{
	GameEngine &ge = GameEngine::get();

	m_map.load();

	float w, h;
	ge.getAssetHandler()->getAs<Texture>(m_map.getMapTextureID())->getSize(&w, &h);
	ge.setWorldBounds(0, 0, w, h);
	spawnPlayer(this);
	ge.getLayerHandler()->add(std::make_unique<HUD>());
}

void Tutorial_0::unload()
{
	GameEngine &ge = GameEngine::get();

	ge.getLayerHandler()->remove(ge.getLayerHandler()->getLayer("HUD"));
	m_map.unload();
}

void Tutorial_0::update(double deltaTime) {}

void Tutorial_0::render()
{
	m_map.render(this);
}