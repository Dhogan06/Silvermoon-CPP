#pragma once

#include "entity/entity.hpp"

class MapLink : public Entity
{
   public:
    MapLink(std::string destination);
    ~MapLink() = default;

    void load() override;
    void unload() override;
    void update(double deltaTime) override;
    void render() override;

   private:
    std::string m_destination = "";
};