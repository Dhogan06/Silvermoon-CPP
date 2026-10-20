#pragma once

#include <vector>
#include <memory>
#include <queue>
#include <variant>

#include "layer/layer.hpp"

class LayerHandler
{
   public:
	void update(double deltaTime);
	void render();

	void add(std::unique_ptr<Layer> layer);
	void remove(Layer *layer);
	void replace(
		std::unique_ptr<Layer> new_layer,
		Layer *old_layer);

	void handleRequests();

	Layer *getLayer(std::uint8_t index);
	Layer *getLayer(std::string name);

	inline std::vector<std::unique_ptr<Layer>> *const getActiveLayers() { return &m_activeLayers; }

   private:
	struct AddRequest
	{
		std::unique_ptr<Layer> layer;
	};
	struct RemoveRequest
	{
		Layer *layer;
	};
	struct ReplaceRequest
	{
		std::unique_ptr<Layer> new_layer;
		Layer *old_layer;
	};
	std::queue<std::variant<AddRequest, RemoveRequest, ReplaceRequest>> m_requests;
	std::vector<std::unique_ptr<Layer>> m_activeLayers;
};