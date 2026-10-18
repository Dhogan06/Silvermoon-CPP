#pragma once

#include <string>

#include "layer/layer.hpp"

class StartLayer : public Layer
{
   public:
	StartLayer()
		: Layer(
			  "StartLayer",
			  5)
	{
	}
	~StartLayer() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};