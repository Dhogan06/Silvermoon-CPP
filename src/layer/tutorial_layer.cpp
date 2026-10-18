#include "layer/tutorial_layer.hpp"

#include <memory>

#include "SDL3/SDL_video.h"
#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "entity/player.hpp"
#include "game_engine.hpp"
#include "layer/hud_layer.hpp"
#include "layer/layer.hpp"
#include "map/map.hpp"

Player player;

void TutorialLayer::load()
{
	player.load();
	int x, y, w, h;
	SDL_GetWindowSize(GameEngine::get().getWindow(), &w, &h);

	TransformData td = player.getComponent<Transform>()->getTransformData();

	x = (float)w / 2 - td.w / 2;
	y = (float)h / 2 - td.h / 2;

	GameEngine::get().getRenderHandler()->setRenderReference(&player);
	GameEngine::get().getRenderHandler()->setOffset(x, y);
	GameEngine::get().getLayerHandler()->add(std::make_unique<MapLayer>());
}

void TutorialLayer::unload()
{
	GameEngine::get().getLayerHandler()->remove(
		GameEngine::get().getLayerHandler()->getLayer("MapLayer"));
}

void TutorialLayer::update(double deltaTime)
{
	player.update(deltaTime);
}

void TutorialLayer::render()
{
	player.render();
}