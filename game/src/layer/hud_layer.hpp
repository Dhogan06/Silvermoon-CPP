#pragma once

#include "layer/layer.hpp"

class HUDLayer : public Layer
{
   public:
	HUDLayer()
		: Layer(
			  "HUDLayer",
			  10,
			  false,
			  true)
	{
	}
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};