#include <memory>
#include <algorithm>

#include "layers.hpp"

std::unique_ptr<Layer> Layer::replace(std::unique_ptr<Layer> layer)
{
    auto it = std::find_if(activeLayers.begin(), activeLayers.end(),
        [this](const std::unique_ptr<Layer>& p) { return p.get() == this; });

    if (it == activeLayers.end())
        return nullptr;               // this layer isn't active

    std::swap(*it, layer);            // new layer takes the slot; 'layer' now holds the old one
    return layer;                     // hand ownership of the old layer to the caller
}