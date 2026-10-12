#pragma once
#include <SDL3/SDL.h>

struct EntityTransform {
    float &x;
    float &y;
    float &w;
    float &h;
    struct {
        float &x;
        float &y;
    } vel;
};

class Entity
{
   public:
    Entity(float x, float y) : m_x(x), m_y(y) {}
    virtual ~Entity() = default;
    virtual void update(double deltaTime) = 0;
    virtual void render(SDL_Renderer* renderer) = 0;
    inline EntityTransform getTransform()
    {
        return EntityTransform{m_x, m_y, m_w, m_h, {m_vel.x, m_vel.y}};
    };
   private:
    float m_x;
    float m_y;
    float m_w = 32;
    float m_h = 32;
    struct {
        float x;
        float y;
    } m_vel;
};