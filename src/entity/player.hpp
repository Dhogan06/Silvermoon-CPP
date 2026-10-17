#pragma once
#include <SDL3/SDL_render.h>

#include "entity/entity.hpp"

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
	void load();
	void unload();
	void update(double deltaTime);
	void render(Layer* layer);
};