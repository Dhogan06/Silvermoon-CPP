#pragma once

#include <string>
#include "layers/layers.hpp"

class StartLayer : public Layer
{
   public:
	StartLayer(std::string name, std::uint8_t zIndex)
		: Layer(name, zIndex)
	{
	}
	~StartLayer() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};