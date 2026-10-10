#pragma once
#include <memory>
#include <vector>

class Layer
{
   public:
    Layer() {}
    virtual ~Layer() = default;
    virtual void update(double deltaTime) = 0;
    virtual void render() = 0;
    std::unique_ptr<Layer> replace(std::unique_ptr<Layer> layer);
};

inline std::vector<std::unique_ptr<Layer>> activeLayers;
