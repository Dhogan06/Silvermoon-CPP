#include "entity/player.hpp"

#include <SDL3/SDL_render.h>

#include <cstdint>

#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_video.h"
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
	EntityTransform et)
	{
	
	switch (direction)
	{
		case Up:
		{
			et.y -= et.speed * deltaTime;
			break;
		}
		case Down:
		{
			et.y += et.speed * deltaTime;
			break;
		}
		case Left:
		{
			et.x -= et.speed * deltaTime;
			break;
		}
		case Right:
		{
			et.x += et.speed * deltaTime;
			break;
		}
	}
}

void Player::load()
{

}

void Player::unload()
{

}

void Player::update(double deltaTime)
{
	GameEngine &ge = GameEngine::get();
	EntityTransform et = getTransform();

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
	if (et.x < 0)
	{
		et.x = 0;
		return;
	}
	if (et.y < 0)
	{
		et.y = 0;
		return;
	}
	if (et.x + et.w > windowWidth)
	{
		et.x = windowWidth - et.w;
		return;
	}
	if (et.y + et.h > windowHeight) 
	{
		et.y = windowHeight - et.h;
		return;
	}

	if (!(pressedCount > 0))
	{
		return;
	}

	if (movementKeysPressed[0]) move(Up, deltaTime, et);
	else if (movementKeysPressed[1]) move(Down, deltaTime, et);
	else if (movementKeysPressed[2]) move(Left, deltaTime, et);
	else if (movementKeysPressed[3]) move(Right, deltaTime, et);
}

void Player::render(Layer* layer)
{
	GameEngine &ge = GameEngine::get();
	EntityTransform et = getTransform();
	RenderHandler::RenderJob job{et.x, et.y, et.w, et.h, SDL_Color{255, 0, 0, 255}, layer};
	ge.getRenderHandler()->registerJob(job);
}