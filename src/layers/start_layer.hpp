#pragma once

#include <string>
#include "layers/layers.hpp"

class StartLayer : public Layer
{
   public:
	StartLayer()
		: Layer("StartLayer", 5)
	{
	}
	~StartLayer() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};