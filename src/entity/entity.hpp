#pragma once
#include <SDL3/SDL_render.h>
#include "layers/layers.hpp"

struct EntityTransform
{
	float &x;
	float &y;
	float &w;
	float &h;
	float &speed;
};

class Entity
{
   public:
	Entity(
		float x,
		float y)
		: m_x(x)
		, m_y(y)
	{
	}
	virtual ~Entity() = default;
	virtual void update(double deltaTime) = 0;
	virtual void render(Layer * layer) = 0;
	inline EntityTransform getTransform()
	{
		return EntityTransform{ m_x, m_y, m_w, m_h, m_speed };
	};

   private:
	float m_x;
	float m_y;
	float m_w = 32;
	float m_h = 32;
	float m_speed = 100;
};