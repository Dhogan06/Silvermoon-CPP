
#pragma once

#include "layer/layer.hpp"
#include "map/map.hpp"
#include "util/names.hpp"

class Tutorial_1 : public Layer
{
   public:
	Tutorial_1()
		: Layer(5)
	{
		name = TUTORIAL_1_N;
	}
	~Tutorial_1() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;

   private:
	Map m_map = Map("assets/maps/tutorial_1.json", this);
};