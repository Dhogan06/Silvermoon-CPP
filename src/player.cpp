#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>

#include "./player.hpp"
#include "./keybinds.hpp"

void Player::movement(double deltaTime)
{
    bool movementKeysPressed[] = {
        keybinds[SDLK_W].pressed,
        keybinds[SDLK_S].pressed,
        keybinds[SDLK_A].pressed,
        keybinds[SDLK_D].pressed,
    };

    int pressedCount = 0;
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
        m_y -= m_speed * deltaTime;
    }
    else if (movementKeysPressed[1])
    {
        m_y += m_speed * deltaTime;
    }
    else if (movementKeysPressed[2])
    {
        m_x -= m_speed * deltaTime;
    }
    else if (movementKeysPressed[3])
    {
        m_x += m_speed * deltaTime;
    }
}

void Player::update(double deltaTime) { movement(deltaTime); }

void Player::render(SDL_Renderer* renderer)
{
    SDL_FRect pos{.x = m_x, .y = m_y, .w = m_w, .h = m_h};
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &pos);
}