#pragma once
#include <SDL3/SDL_render.h>

#include "entity/entity.hpp"

class Player : public Entity
{
   public:
	Player() {}
	~Player() = default;
	void load();
	void unload();
	void update(double deltaTime);
	void render();
};