#include "render_handler.hpp"

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

#include <algorithm>

#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "game_engine.hpp"
#include "util/rect.hpp"
#include "util/texture.hpp"
#include "util/types.hpp"
// #include "asset_handler.hpp"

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
			const int za = a.parentLayer->getZIndex() + a.zIndexOffset;
			const int zb = b.parentLayer->getZIndex() + b.zIndexOffset;
			if (za != zb) return za < zb;

			if (a.parentLayer != b.parentLayer)
				return std::less<const Layer *>{}(a.parentLayer, b.parentLayer);

			const bool aY = a.parentLayer->isOrderByY() && a.orderByY;
			const bool bY = b.parentLayer->isOrderByY() && b.orderByY;

			if (aY != bY) return !aY;
			if (aY) return a.rect.y < b.rect.y;
			return false;
		});

	struct
	{
		float x = 0;
		float y = 0;
		float w = 0;
		float h = 0;
	} ref;
	if (Entity **entity = std::get_if<Entity *>(&m_renderRef))
	{
		Rect *rect = (*entity)->getComponent<Transform>()->getRect();
		ref.x = rect->x;
		ref.y = rect->y;
		ref.w = rect->w;
		ref.h = rect->h;
	}
	else if (RenderRefPos *rrp = std::get_if<RenderRefPos>(&m_renderRef))
	{
		ref.x = rrp->x;
		ref.y = rrp->y;
	}
	// Clamp to bounds x & y
	ref.x = std::max(ref.x, m_offset.x + ge.getWorldBounds()->x);
	ref.y = std::max(ref.y, m_offset.y + ge.getWorldBounds()->y);
	// Clamp to bounds w & h
	ref.x = std::min(ref.x, ge.getWorldBounds()->w - m_offset.x - ref.w);
	ref.y = std::min(ref.y, ge.getWorldBounds()->h - m_offset.y - ref.h);

	for (const RenderJob &job : m_jobs)
	{
		float x, y;
		if (job.parentLayer->isRenderOnScreen())
		{
			x = job.rect.x;
			y = job.rect.y;
		}
		else
		{
			x = job.rect.x - ref.x + m_offset.x;
			y = job.rect.y - ref.y + m_offset.y;
		}

		SDL_FRect rect{ x, y, job.rect.w, job.rect.h };
		if (const Color *color = std::get_if<Color>(&job.sprite))
		{
			SDL_SetRenderDrawColor(ge.getRenderer(), color->r, color->g, color->b, color->a);
			SDL_RenderFillRect(ge.getRenderer(), &rect);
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