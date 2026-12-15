#include "render_handler.hpp"

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

#include <algorithm>

#include "entity/entity.hpp"
#include "game_engine.hpp"
#include "util/rect.hpp"
#include "util/texture.hpp"
#include "util/types.hpp"

namespace
{
void renderColor(
	SDL_FRect rect,
	const Color *color)
{
	GameEngine &ge = GameEngine::get();
	SDL_SetRenderDrawColor(ge.getRenderer(), color->r, color->g, color->b, color->a);
	SDL_RenderFillRect(ge.getRenderer(), &rect);
}

Vector2 referenceMath(RenderHandler::RenderJob job)
{
	Rect *renderBounds = job.parentLayer->getRenderBounds();
	Rect *renderRef = job.parentLayer->getRenderReference();
	if (!renderRef)
	{
		Rect ref = {0, 0, 0, 0};
		renderRef = &ref;
	}
	Vector2 *renderOffset = job.parentLayer->getRenderOffset();

	Vector2 ref{ renderRef->x, renderRef->y };

	ref.x = std::max(ref.x, renderOffset->x + renderBounds->x);
	ref.y = std::max(ref.y, renderOffset->y + renderBounds->y);
	ref.x = std::min(ref.x, renderBounds->w - renderOffset->x - renderRef->w);
	ref.y = std::min(ref.y, renderBounds->h - renderOffset->y - renderRef->h);

	return ref;
}
}  // namespace

void RenderHandler::render()
{
	if (m_jobs.empty()) return;
	GameEngine &ge = GameEngine::get();

	std::erase_if(m_jobs, [](const RenderJob &j) { return j.parentLayer == nullptr; });

	std::stable_sort(
		m_jobs.begin(),
		m_jobs.end(),
		[](const RenderJob &a, const RenderJob &b)
		{
			const int za = a.parentLayer->getZIndex();
			const int zb = b.parentLayer->getZIndex();
			if (za != zb) return za < zb;

			if (a.parentLayer != b.parentLayer)
				return std::less<const Layer *>{}(a.parentLayer, b.parentLayer);

			if (a.parentLayer->isYOrdered()) return a.rect.y < b.rect.y;
			return false;
		});

	int lastLayerId = 0;
	Vector2 ref;
	for (const RenderJob &job : m_jobs)
	{
		Vector2 *renderOffset = job.parentLayer->getRenderOffset();
		if (lastLayerId != job.parentLayer->id) 
		{
			ref = referenceMath(job);
			lastLayerId = job.parentLayer->id;
		}

		float x, y;
		x = job.rect.x - ref.x + renderOffset->x;
		y = job.rect.y - ref.y + renderOffset->y;

		SDL_FRect rect{ x, y, job.rect.w, job.rect.h };
		if (const Color *color = std::get_if<Color>(&job.sprite))
		{
			renderColor({ x, y, job.rect.w, job.rect.h }, color);
		}
		else if (const AssetID *texture = std::get_if<AssetID>(&job.sprite))
		{
			SDL_RenderTexture(
				ge.getRenderer(),
				ge.getAssetHandler()->getAs<Texture>(*texture)->get(),
				nullptr,
				&rect);
		}
	}
	m_jobs.clear();
}