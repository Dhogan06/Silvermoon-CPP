#include "layer/tutorial_layer.hpp"

#include <memory>

#include "SDL3/SDL_video.h"
#include "entity/component/transform.hpp"
#include "entity/player.hpp"
#include "game_engine.hpp"
#include "layer/hud_layer.hpp"

Player player;

void TutorialLayer::load()
{
	GameEngine &ge = GameEngine::get();
	player.load();
	player.setParentLayer(this);
	int x, y, w, h;
	SDL_GetWindowSize(GameEngine::get().getWindow(), &w, &h);

	TransformData td = player.getComponent<Transform>()->getTransformData();

	x = (float)w / 2 - td.w / 2;
	y = (float)h / 2 - td.h / 2;

	ge.getRenderHandler()->setRenderReference(&player);
	ge.getRenderHandler()->setOffset(x, y);

	ge.getLayerHandler()->add(std::make_unique<MapLayer>());
	ge.getLayerHandler()->add(std::make_unique<HUDLayer>());
}

void TutorialLayer::unload()
{
	GameEngine &ge = GameEngine::get();
	ge.getLayerHandler()->remove(
		ge.getLayerHandler()->getLayer("MapLayer"));

	ge.getLayerHandler()->remove(
		ge.getLayerHandler()->getLayer("HUDLayer"));

}

void TutorialLayer::update(double deltaTime)
{
	player.update(deltaTime);
}

void TutorialLayer::render()
{
	player.render();
}