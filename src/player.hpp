#pragma once
#include <SDL3/SDL.h>

#include "entity.hpp"

class Player : public Entity
{
   public:
	Player(
		float x,
		float y)
		: Entity(
			  x,
			  y)
	{
	}
	~Player() = default;
	void movement(double deltaTime);
	void update(double deltaTime);
	void render(SDL_Renderer *renderer);

   private:
	float m_speed = 100;
};