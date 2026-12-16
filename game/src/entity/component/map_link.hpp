#pragma once

#include <string>
#include "entity/component/component.hpp"

class MapLink final : public Component
{
   public:
    MapLink(Entity &entity, std::string destination);
    ~MapLink() = default;

    void load() override;
    void unload() override;
    void update(double deltaTime) override;
    void render() override;

   private:
    int m_timer = 0;
    std::string m_destination = "";
};