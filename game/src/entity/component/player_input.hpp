#pragma once

#include "entity/component/component.hpp"

class PlayerInput final : public Component
{
   public:
    PlayerInput(Entity &entity);
    ~PlayerInput() = default;

    void load() override;
    void unload() override;
    void update(double deltaTime) override;
    void render() override;

//    private:
};