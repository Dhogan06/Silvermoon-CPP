#include <iostream>
#include <memory>

#include "game_engine.hpp"
#include "layer/start_layer.hpp"
#include "metadata.hpp"

int main()
{
	if (GameEngine::get().init(SILVERMOON_NAME) != 0)
	{
		std::cerr << "Error: Failed to create GameEngine!" << std::endl;
	}

	GameEngine::get().getLayerHandler()->add(std::make_unique<StartLayer>());
	GameEngine::get().loop();

	GameEngine::get().cleanup();

	return 0;
}
