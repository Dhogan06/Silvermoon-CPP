
#pragma once

#include "layer/layer.hpp"
#include "map/map.hpp"

class Tutorial_1 : public Layer
{
   public:
	Tutorial_1()
		: Layer(
			  "tutorial_1",
			  5)
	{
	}
	~Tutorial_1() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;

   private:
	Map m_map = Map("assets/maps/tutorial_1.json");
};