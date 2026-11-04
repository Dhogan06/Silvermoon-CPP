#include "layer/tutorial_layer.hpp"

#include <SDL3/SDL_render.h>

#include <memory>

#include "entity/test_object.hpp"
#include "entity/player.hpp"
#include "game_engine.hpp"
#include "layer/hud_layer.hpp"

void TutorialLayer::load()
{
	GameEngine &ge = GameEngine::get();

	m_map.load();

	float w, h;
	SDL_GetTextureSize(m_map.getMapTexture(), &w, &h);
	ge.setWorldBounds(0, 0, w, h);

	std::unique_ptr<Player> player = std::make_unique<Player>();
	player->setParentLayer(this);
	ge.getEntityHandler()->add(std::move(player));
	
	std::unique_ptr<TestObject> testObj = std::make_unique<TestObject>();
	testObj->setParentLayer(this);
	ge.getEntityHandler()->add(std::move(testObj));

	ge.getLayerHandler()->add(std::make_unique<HUDLayer>());
}

void TutorialLayer::unload()
{
	GameEngine &ge = GameEngine::get();

	ge.getLayerHandler()->remove(ge.getLayerHandler()->getLayer("HUDLayer"));
	m_map.unload();
}

void TutorialLayer::update(double deltaTime) {}

void TutorialLayer::render()
{
	GameEngine &ge = GameEngine::get();
	float w, h;
	SDL_GetTextureSize(m_map.getMapTexture(), &w, &h);
	RenderHandler::RenderJob job;
	job.rect.x = 0;
	job.rect.y = 0;
	job.rect.w = (float)w;
	job.rect.h = (float)h;
	job.sprite = m_map.getMapTexture();
	job.parentLayer = this;
	job.orderByY = false;
	ge.getRenderHandler()->registerJob(job);
}