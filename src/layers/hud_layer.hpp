#pragma once

#include "layers/layers.hpp"

class HUDLayer : public Layer
{
   public:
    HUDLayer() : Layer("HUDLayer", 10) {}
    void load() override;
    void unload() override;
    void update(double deltaTime) override;
    void render() override;
   private:
};