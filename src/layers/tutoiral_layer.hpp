#pragma once

#include <string>
#include "layers/layers.hpp"

class TutoiralLayer : public Layer
{
   public:
	TutoiralLayer(std::string name, std::uint8_t zIndex)
		: Layer(name, zIndex)
	{
	}
	~TutoiralLayer() = default;
	void update(double deltaTime) override;
	void render() override;
};