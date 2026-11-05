#pragma once

#include "entity/entity.hpp"

/**
 * @brief The entity that the player controls
 * 
 */
class Player : public Entity
{
   public:
	Player() : Entity("player") {}
	~Player() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};