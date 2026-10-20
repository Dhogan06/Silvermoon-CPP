#include "layer/tutorial_layer.hpp"

#include <memory>

#include "SDL3/SDL_render.h"
#include "entity/player.hpp"
#include "game_engine.hpp"
#include "layer/hud_layer.hpp"

void TutorialLayer::load()
{
	GameEngine &ge = GameEngine::get();
	
	m_map.load();

	float w, h;
	SDL_GetTextureSize(m_map.getMapTexture(), &w, &h);
	ge.getRenderHandler()->setWorldBounds(0, 0, w, h);

	std::unique_ptr<Player> player = std::make_unique<Player>();
	player->setParentLayer(this);
	ge.getEntityHandler()->add(std::move(player));
	
	ge.getLayerHandler()->add(std::make_unique<HUDLayer>());
}

void TutorialLayer::unload()
{
	GameEngine &ge = GameEngine::get();
	
	ge.getLayerHandler()->remove(ge.getLayerHandler()->getLayer("HUDLayer"));
	m_map.unload();
}

void TutorialLayer::update(double deltaTime)
{
}

void TutorialLayer::render()
{
	GameEngine &ge = GameEngine::get();
	float w, h;
	SDL_GetTextureSize(m_map.getMapTexture(), &w, &h);
	RenderHandler::RenderJob job;
	job.x = 0;
	job.y = 0;
	job.w = (float)w;
	job.h = (float)h;
	job.sprite = m_map.getMapTexture();
	job.parentLayer = this;
	job.orderByY = false;
	// job.zIndexOffset = -this->getZIndex();
	ge.getRenderHandler()->registerJob(job);
}