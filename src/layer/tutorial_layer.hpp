#pragma once

#include <string>

#include "layer/layer.hpp"
#include "map/map.hpp"

class TutorialLayer : public Layer
{
   public:
	TutorialLayer()
		: Layer(
			  "TutorialLayer",
			  5)
	{
	}
	~TutorialLayer() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;

   private:
	Map m_map = Map("assets/maps/tutorial_0.json");
};