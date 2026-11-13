#pragma once

#include "layer/layer.hpp"

class HUD : public Layer
{
   public:
	HUD()
		: Layer(
			  "HUD",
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