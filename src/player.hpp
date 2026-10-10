#pragma once
#include <SDL3/SDL.h>

class Player
{
   public:
    Player(float x, float y) : m_x(x), m_y(y) {}
    ~Player() = default;
    void movement(double deltaTime);
    void update(double deltaTime);
    void render(SDL_Renderer* renderer);
   private:
    float m_x = 0;
    float m_y = 0;
    float m_w = 32;
    float m_h = 32;
    float m_speed = 100;
};