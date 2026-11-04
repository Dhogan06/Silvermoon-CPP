#pragma once

#include "entity/entity.hpp"

class TestObject : public Entity
{
   public:
    TestObject() : Entity() {}
    ~TestObject() = default;
    void load() override;
    void unload() override;
    void update(double deltaTime) override;
    void render() override;
};