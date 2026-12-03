#pragma once

#include <variant>
#include <vector>

#include "util/color.hpp"
#include "util/rect.hpp"
#include "util/types.hpp"

struct SDL_Texture;
class Entity;
class Layer;

class RenderHandler
{
   public:
	struct RenderJob
	{
		Rect rect;
		std::variant<Color, AssetID> sprite;
		Layer *parentLayer = nullptr;
	};

	void render();

	inline void registerJob(const RenderJob &job) { m_jobs.push_back(job); }
	
   private:
	std::vector<RenderJob> m_jobs;
};