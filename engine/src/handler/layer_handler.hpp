#pragma once

#include <memory>
#include <vector>

#include "layer/layer.hpp"


/// Handles registering, enabling, diabling, loading, and unloading layers.
///
/// Layers are registered and then enabled to 
/// render it. Disabled to stop rendering.
class LayerHandler
{
   public:
	LayerHandler() = default;
	~LayerHandler() = default;

	LayerHandler(const LayerHandler &) = delete;
	LayerHandler &operator=(const LayerHandler &) = delete;
	LayerHandler(LayerHandler &&) = delete;
	LayerHandler &operator=(LayerHandler &&) = delete;

	/// Updates all of the active layers.
	///
	/// @param deltaTime The time between each update. Use for per-second instead of per-update.
	void update(double deltaTime);

	/// Renders all of the active layers.
	void render();
	

	/// Used to register a layer to the handler.
	///
	/// @param layer The layer to register.
	/// @returns The id of the layer in the vector.
	int registerLayer(std::unique_ptr<Layer> layer);

	/// Used to enable a layer.
	/// Enabling a layer allows it to update and render.
	///
	/// @param layer The layer to activte.
	void enableLayer(Layer *layer);

	/// Used to disable a layer.
	/// Disabling a layer stops it from being updated, and rendered.
	///
	/// @param layer The layer to disable.
	void disableLayer(Layer *layer);


	/// Begin iterator for layer vector.
	///
	/// @returns An iterator to the first element in the layers vector.
	inline auto begin() { return m_layers.begin(); }

	/// End iterator for layer vector.
	///
	/// @returns An iterator to the last element in the layers vector. 
	inline auto end() { return m_layers.end(); }

   protected:
	inline std::vector<Layer *> *const getActiveLayers() { return &m_activeLayers; }

   private:
	std::vector<std::unique_ptr<Layer>> m_layers;
	std::vector<Layer *> m_activeLayers;
};