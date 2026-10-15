#include <algorithm>
#include <memory>

#include "game_engine.hpp"
#include "layers.hpp"

std::unique_ptr<Layer> Layer::replace(std::unique_ptr<Layer> layer)
{
	GameEngine& ge = GameEngine::get();
	auto it = std::find_if(
		ge.getActiveLayers().begin(),
		ge.getActiveLayers().end(),
		[this](const auto &layer) { return layer.get() == this; });

	if (it == ge.getActiveLayers().end())
		return nullptr;

	// std::swap(it, layer);
	layer->load();
	it->swap(layer);
	layer->unload();
	return layer;
}