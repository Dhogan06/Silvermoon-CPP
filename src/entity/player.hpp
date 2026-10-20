#pragma once
#include <SDL3/SDL_render.h>

#include "entity/entity.hpp"

class Player : public Entity
{
   public:
	Player() {}
	~Player() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};