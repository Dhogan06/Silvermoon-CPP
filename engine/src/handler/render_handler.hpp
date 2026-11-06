#pragma once

#include <cstdint>
#include <variant>
#include <vector>

// #include "layer/layer.hpp"
// #include "entity/entity.hpp"
#include "util/color.hpp"
#include "util/rect.hpp"
#include "util/texture.hpp"

struct SDL_Texture;
class Entity;
class Layer;

class RenderHandler
{
   public:
	struct RenderJob
	{
		Rect rect;
		std::variant<Color, SDL_Texture *> sprite;
		Layer *parentLayer = nullptr;
		uint8_t zIndexOffset = 0;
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
	std::vector<RenderJob> m_jobs;
	std::variant<RenderRefPos, Entity *> m_renderRef = RenderRefPos{0, 0};
};