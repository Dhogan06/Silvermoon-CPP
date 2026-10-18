#pragma once

#include <SDL3/SDL_render.h>

#include <string>

#include "game_engine.hpp"
#include "layer/layer.hpp"
#include "map/map.hpp"

class MapLayer : public Layer
{
   public:
	MapLayer()
		: Layer(
			  "MapLayer",
			  0,
			  false,
			  false)
	{
	}
	void load() { m_map.load(); }
	void unload() { m_map.unload(); }
	void update(double deltaTime) {}
	void render()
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
		ge.getRenderHandler()->registerJob(job);
	}

   private:
	Map m_map = Map("assets/maps/tutorial.json");
};

class TutorialLayer : public Layer
{
   public:
	TutorialLayer()
		: Layer(
			  "TutorialLayer",
			  5)
	{
	}
	~TutorialLayer() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};