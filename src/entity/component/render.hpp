#pragma once

#include "entity/component/component.hpp"

class Render : public Component
{
   public:
    Render(Entity *entity) : Component(entity) {}
    void load() override {}
    void unload() override {}
    void render() override {}
    void update(double deltaTime) override {}
   private:
};