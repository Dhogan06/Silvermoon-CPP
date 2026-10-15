#pragma once

#include <string>
#include "layers/layers.hpp"
#include "map/map.hpp"

class TutorialLayer : public Layer
{
   public:
	TutorialLayer(std::string name, std::uint8_t zIndex)
		: Layer(name, zIndex)
	{
	}
	~TutorialLayer() = default;
	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;
   private:
	Map m_map = Map("assets/maps/tutorial.json");
};