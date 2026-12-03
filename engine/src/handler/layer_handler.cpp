#include "handler/layer_handler.hpp"

#include <memory>

#include "util/identity.hpp"

namespace {
ID id_counter = 0;
}

void LayerHandler::update(double deltaTime)
{
	for (Layer *layer : *getActiveLayers())
	{
		layer->update(deltaTime);
	}
}

void LayerHandler::render()
{
	for (Layer *layer : *getActiveLayers())
	{
		layer->render();
	}
}

int LayerHandler::registerLayer(std::unique_ptr<Layer> layer)
{
	id_counter++;
	layer->id = id_counter;
	m_layers.push_back(std::move(layer));
	return m_layers.size()-1;
}

void LayerHandler::enableLayer(Layer *layer)
{
	m_activeLayers.emplace_back(layer);
	layer->load();
}

void LayerHandler::disableLayer(Layer *layer)
{
	layer->unload();
	std::erase_if(m_activeLayers, [layer](const Layer *layerA)
	{
		return layer == layerA;
	});
}