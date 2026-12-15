#pragma once

#include <string>

#include "layer/layer.hpp"
#include "map/map.hpp"
#include "util/names.hpp"

class Tutorial_0 : public Layer
{
   public:
	Tutorial_0()
		: Layer(5)
	{
		name = TUTORIAL_0_N;
	}
	~Tutorial_0() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;

   private:
	Map m_map = Map("assets/maps/tutorial_0.json", this);
};