#pragma once

#include "layers/layers.hpp"

class WorldLayer : public Layer
{
   public:
	WorldLayer()
		: Layer()
	{
	}
	~WorldLayer() override {}
	void update(double deltaTime) override
	{
        // TODO: fix player update
		// player->update(deltaTime);
	}
	void render() override
	{
        // TODO: fix player render
		// player->render(context.getWindowContext().renderer);
	}
};