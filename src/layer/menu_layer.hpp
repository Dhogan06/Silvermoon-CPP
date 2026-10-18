#pragma once

#include "layer/layer.hpp"

class MenuLayer : public Layer
{
   public:
	MenuLayer(
		std::string name,
		std::uint8_t zIndex)
		: Layer(
			  name,
			  zIndex)
	{
	}
	~MenuLayer() = default;
	void update(double deltaTime) override;
	void render() override;
};