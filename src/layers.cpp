#include <memory>
#include <algorithm>

#include "layers.hpp"

std::unique_ptr<Layer> Layer::replace(std::unique_ptr<Layer> layer)
{
    auto it = std::find_if(activeLayers.begin(), activeLayers.end(),
    [this](const auto& pair) { 
        return pair.second.get() == this; 
    });

    if (it == activeLayers.end())
        return nullptr;

    std::swap(it->second, layer);
    return layer;
}