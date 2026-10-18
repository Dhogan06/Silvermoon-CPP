#pragma once

#include <string>

#include "layer/layer.hpp"

class StartLayer : public Layer
{
   public:
	StartLayer()
		: Layer(
			  "StartLayer",
			  0,
			  false,
			  true)
	{
	}
	~StartLayer() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};