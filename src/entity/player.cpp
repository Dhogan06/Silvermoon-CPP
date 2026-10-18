#include "entity/player.hpp"

#include <SDL3/SDL_render.h>

#include <cstdint>
#include <iostream>
#include <memory>

#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_video.h"
#include "entity/component/render.hpp"
#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "game_engine.hpp"
#include "util/keybinds.hpp"

enum Direction
{
	Up,
	Down,
	Left,
	Right,
};

void move(
	Direction direction,
	double deltaTime,
	TransformData dt)
{
	switch (direction)
	{
		case Up:
		{
			dt.y -= dt.speed * deltaTime;
			break;
		}
		case Down:
		{
			dt.y += dt.speed * deltaTime;
			break;
		}
		case Left:
		{
			dt.x -= dt.speed * deltaTime;
			break;
		}
		case Right:
		{
			dt.x += dt.speed * deltaTime;
			break;
		}
	}
}

void Player::load() 
{
	addComponent(std::make_unique<Render>(this));
	addComponent(std::make_unique<Transform>(this));
}

void Player::unload() {}

void Player::update(double deltaTime)
{
	GameEngine &ge = GameEngine::get();
	TransformData dt = getComponent<Transform>()->getTransformData();

	bool movementKeysPressed[] = {
		keybinds[SDLK_W].pressed,
		keybinds[SDLK_S].pressed,
		keybinds[SDLK_A].pressed,
		keybinds[SDLK_D].pressed,
	};

	std::uint8_t pressedCount = 0;
	for (bool isPressed : movementKeysPressed)
		if (isPressed) pressedCount++;

	int windowWidth, windowHeight;
	SDL_GetWindowSize(ge.getWindow(), &windowWidth, &windowHeight);

	if (!(pressedCount > 0))
	{
		return;
	}

	if (movementKeysPressed[0]) move(Up, deltaTime, dt);
	else if (movementKeysPressed[1]) move(Down, deltaTime, dt);
	else if (movementKeysPressed[2]) move(Left, deltaTime, dt);
	else if (movementKeysPressed[3]) move(Right, deltaTime, dt);
	std::cout << dt.x << std::endl;
}

void Player::render()
{
	GameEngine &ge = GameEngine::get();
	TransformData dt = getComponent<Transform>()->getTransformData();
	RenderHandler::RenderJob job{ dt.x, dt.y, dt.w, dt.h, SDL_Color{ 255, 0, 0, 255 }, 5 };
	ge.getRenderHandler()->registerJob(job);
}