#include <SDL3/SDL_render.h>
#include <cstdint>

#include "game_engine.hpp"
#include "util/keybinds.hpp"
#include "entity/entity.hpp"
#include "entity/player.hpp"

void Player::movement(double deltaTime)
{
	EntityTransform et = getTransform();
	bool movementKeysPressed[] = {
		keybinds[SDLK_W].pressed,
		keybinds[SDLK_S].pressed,
		keybinds[SDLK_A].pressed,
		keybinds[SDLK_D].pressed,
	};

	std::uint8_t pressedCount = 0;
	for (bool isPressed : movementKeysPressed)
	{
		if (isPressed)
		{
			pressedCount++;
		}
	}
	if (!(pressedCount > 0))
	{
		return;
	}

	if (movementKeysPressed[0])
	{
		et.y -= m_speed * deltaTime;
	}
	else if (movementKeysPressed[1])
	{
		et.y += m_speed * deltaTime;
	}
	else if (movementKeysPressed[2])
	{
		et.x -= m_speed * deltaTime;
	}
	else if (movementKeysPressed[3])
	{
		et.x += m_speed * deltaTime;
	}
}

void Player::update(double deltaTime)
{
	movement(deltaTime);
}

void Player::render()
{
	GameEngine &ge = GameEngine::get();
	EntityTransform et = getTransform();
	SDL_FRect pos{et.x, et.y, et.w, et.h};
	SDL_SetRenderDrawColor(ge.getRenderer(), 255, 0, 0, 255);
	SDL_RenderFillRect(ge.getRenderer(), &pos);
}