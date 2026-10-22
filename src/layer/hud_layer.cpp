#include "layer/hud_layer.hpp"

#include "game_engine.hpp"

// TODO: Move this to a better place once available.
int health = 65;
int max_health = 100;

void HUDLayer::load() {}

void HUDLayer::unload() {}

void HUDLayer::update(double deltaTime) {}

void HUDLayer::render()
{
	GameEngine &ge = GameEngine::get();
	{
		RenderHandler::RenderJob job;
		job.rect.x = 50;
		job.rect.y = 50;
		job.rect.w = 200;
		job.rect.h = 32;
		job.sprite = Color{ 255, 0, 0, 255 };
		job.parentLayer = this;
		job.zIndexOffset = 1;
		ge.getRenderHandler()->registerJob(job);
	}
	{
		RenderHandler::RenderJob job;
		job.rect.x = 50;
		job.rect.y = 50;
		job.rect.w = (float)200 * health / max_health;
		job.rect.h = 32;
		job.sprite = Color{ 0, 255, 0, 255 };
		job.parentLayer = this;
		job.zIndexOffset = 2;
		ge.getRenderHandler()->registerJob(job);
	}
}