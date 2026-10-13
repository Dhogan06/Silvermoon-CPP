#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>

class Tile
{
   public:
	Tile(
		float x,
		float y)
		: m_x(x)
		, m_y(y)
	{
	}
	~Tile() = default;
	void update(double deltaTime);
	void render(SDL_Renderer* renderer);
	void setColor(SDL_Color color)
	{
		m_color = color;
	}
   private:
	float m_x;
	float m_y;
	float m_w = 32;
	float m_h = 32;
	SDL_Color m_color;
};