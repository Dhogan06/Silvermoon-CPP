#pragma once

#include "entity/component/component.hpp"
#include "util/types.hpp"

class Render final : public Component
{
   public:
    Render(Entity &entity);
    explicit Render(Entity &entity, Sprite m_sprite);
    ~Render() = default;

    void load() override;
    void unload() override;
    void update(double deltaTime) override;
    void render() override;

   private:
    Sprite m_sprite;
};