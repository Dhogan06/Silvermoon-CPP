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
			  0)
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
		RenderHandler::RenderJob job{
			0, 0, (float)w, (float)h, m_map.getMapTexture(), this->getZIndex()
		};
		ge.getRenderHandler()->registerJob(job);
	}

   private:
	Map m_map = Map("assets/maps/tutorial.json");
};

class TutorialLayer : public Layer
{
   public:
	TutorialLayer(
		std::string name,
		std::uint8_t zIndex)
		: Layer(
			  name,
			  zIndex)
	{
	}
	~TutorialLayer() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};