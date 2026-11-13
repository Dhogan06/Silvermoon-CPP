#pragma once

#include <string>

#include "layer/layer.hpp"

class StartMenu : public Layer
{
   public:
	StartMenu()
		: Layer(
			  "StartMenu",
			  0,
			  false,
			  true)
	{
	}
	~StartMenu() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};