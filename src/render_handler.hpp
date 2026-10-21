#pragma once

#include <variant>

#include <SDL3/SDL_render.h>

#include "layer/layer.hpp"
#include "entity/entity.hpp"

class RenderHandler
{
   public:
	struct RenderJob
	{
		float x = 0, y = 0, w = 0, h = 0;
		std::variant<SDL_Color, SDL_Texture *> sprite;
		Layer *parentLayer = nullptr;
		std::uint8_t zIndexOffset = 0;
		bool orderByY = true;
	};

	void render();

	inline void registerJob(RenderJob &job) { m_jobs.push_back(job); }
	inline void setRenderReference(Entity *entity) { m_renderRef = entity; }
	inline void setRenderReference(
		float x,
		float y)
	{
		m_renderRef = RenderRefPos{ x, y };
	}
	inline void setOffset(
		float x,
		float y)
	{
		m_offset.x = x;
		m_offset.y = y;
	}
	// Set the bounds that the camera will stick too in the world.
	inline void setWorldBounds(
		float x,
		float y,
		float w,
		float h)
	{
		m_worldBounds.x = x;
		m_worldBounds.y = y;
		m_worldBounds.w = w;
		m_worldBounds.h = h;
	}
	inline auto *getWorldBounds() { return &m_worldBounds; }
	
   private:
	struct RenderRefPos
	{
		float x = 0;
		float y = 0;
	};
	struct
	{
		float x = 0;
		float y = 0;
	} m_offset;
	struct
	{
		float x = 0;
		float y = 0;
		float w = 0;
		float h = 0;
	} m_worldBounds;
	std::vector<RenderJob> m_jobs;
	std::variant<RenderRefPos, Entity *> m_renderRef = RenderRefPos{0, 0};
};