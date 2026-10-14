#pragma once

#include "layers/layers.hpp"

class StartLayer : public Layer
{
   public:
	StartLayer()
		: Layer()
	{
	}
	~StartLayer() override {}
	void update(double deltaTime) override;
	void render() override;
};