#include "handler/layer_handler.hpp"

#include <algorithm>
#include <memory>

// LayerHandler
void LayerHandler::update(double deltaTime)
{
	for (std::unique_ptr<Layer> &layer : *getActiveLayers())
	{
		layer->update(deltaTime);
	}
}

void LayerHandler::render()
{
	for (std::unique_ptr<Layer> &layer : *getActiveLayers())
	{
		layer->render();
	}
}

void LayerHandler::add(std::unique_ptr<Layer> layer)
{
	AddRequest request;
	request.layer = std::move(layer);
	m_requests.emplace(std::move(request));
}

void LayerHandler::remove(Layer *layer)
{
	RemoveRequest request;
	request.layer = layer;
	m_requests.emplace(std::move(request));
}

void LayerHandler::replace(
	std::unique_ptr<Layer> new_layer,
	Layer *old_layer)
{
	ReplaceRequest request;
	request.new_layer = std::move(new_layer);
	request.old_layer = old_layer;
	m_requests.emplace(std::move(request));
}

void LayerHandler::handleRequests()
{
	while (!m_requests.empty())
	{
		auto request = std::move(m_requests.front());
		m_requests.pop();

		if (AddRequest *req = std::get_if<AddRequest>(&request))
		{
			req->layer->load();
			m_activeLayers.push_back(std::move(req->layer));
			continue;
		}
		if (RemoveRequest *req = std::get_if<RemoveRequest>(&request))
		{
			if (!req->layer) continue;
			auto it = std::find_if(
				m_activeLayers.begin(),
				m_activeLayers.end(),
				[req](const std::unique_ptr<Layer> &slot) { return slot.get() == req->layer; });

			if (it == m_activeLayers.end()) continue;
			(*it)->unload();
			it->reset();
			continue;
		}
		if (ReplaceRequest *req = std::get_if<ReplaceRequest>(&request))
		{
			auto it = std::find_if(
				m_activeLayers.begin(),
				m_activeLayers.end(),
				[req](const std::unique_ptr<Layer> &slot) { return slot.get() == req->old_layer; });

			if (it == m_activeLayers.end()) continue;
			req->new_layer->load();
			std::swap(req->new_layer, *it);
			req->new_layer->unload();
			continue;
		}
	}
	std::erase_if(m_activeLayers, [](const std::unique_ptr<Layer> &layer) { return !layer; });
}

Layer *LayerHandler::getLayer(std::uint8_t index)
{
	return getActiveLayers()->at(index).get();
}

Layer *LayerHandler::getLayer(std::string name)
{
	auto it = std::find_if(
		getActiveLayers()->begin(),
		getActiveLayers()->end(),
		[name](const std::unique_ptr<Layer> &layer) { return layer->getName() == name; });

	if (it == getActiveLayers()->end()) return nullptr;

	return it->get();
}