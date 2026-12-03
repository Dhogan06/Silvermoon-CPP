#pragma once

#include "layer/layer.hpp"
#include "util/names.hpp"

#define NotYOrdered false

class HUD : public Layer
{
   public:
	HUD()
		: Layer(
			  10,
			  NotYOrdered)
	{
		name = Hud_n;
	}
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};