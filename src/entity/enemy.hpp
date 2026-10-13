#pragma once

#include <random>

#include "entity/entity.hpp"
#include "util/context.hpp"


class Enemy : public Entity
{
   public:
	Enemy(
		float x,
		float y)
		: Entity(
			  x,
			  y)
	{
	}
	~Enemy() = default;
	void update(double deltaTime) override
	{
        Context& context = Context::get();
		EntityTransform et = getTransform();
		et.x += et.vel.x * deltaTime;
		et.y += et.vel.y * deltaTime;
        int windowX, windowY;
		if (et.x < 0 || et.x + et.w > context.getWindowContext().width)
		{
			et.vel.x *= -1;
		}
		if (et.y < 0 || et.y + et.h > context.getWindowContext().height)
		{
			et.vel.y *= -1;
		}

		m_timer += 1 * deltaTime;
		if (m_timer > 5)
		{
			et.vel.x = (float)(std::rand() % 1000);
			et.vel.y = (float)(std::rand() % 1000);
            m_timer = 0;
		}
	}
	void render(SDL_Renderer *renderer) override
	{
		EntityTransform et = getTransform();
		SDL_FRect rect = { et.x, et.y, et.w, et.h };
		SDL_Color color = { 255, 255, 0, 255 };
		SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
		SDL_RenderFillRect(renderer, &rect);
	}

   private:
	float m_timer;
};