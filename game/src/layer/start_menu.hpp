#pragma once

#include <string>

#include "layer/layer.hpp"
#include "util/names.hpp"

#define NotYOrdered false

class StartMenu : public Layer
{
   public:
	StartMenu()
		: Layer(
			  0,
			  NotYOrdered)
	{
		name = START_MENU_N;
	}
	~StartMenu() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
};