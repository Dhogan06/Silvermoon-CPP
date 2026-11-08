#include "silvermoon.hpp"

#include <cstdint>
#include <iostream>

#include "game_engine.hpp"
#include "layer/start_layer.hpp"
#include "metadata.hpp"

uint8_t init()
{
	if (GameEngine::get().init(SILVERMOON_NAME) != 0)
	{
		std::cerr << "Error: Failed to create GameEngine!" << std::endl;
	}

	GameEngine &ge = GameEngine::get();
	Silvermoon::get().getFonts()->pixelify12 =
		ge.getAssetHandler()->add(Font::fromFile("assets/fonts/PixelifySans-Regular.ttf", 12));
	Silvermoon::get().getFonts()->pixelify24 =
		ge.getAssetHandler()->add(Font::fromFile("assets/fonts/PixelifySans-Regular.ttf", 24));
	Silvermoon::get().getFonts()->pixelify48 =
		ge.getAssetHandler()->add(Font::fromFile("assets/fonts/PixelifySans-Regular.ttf", 48));

	GameEngine::get().getLayerHandler()->add(std::make_unique<StartLayer>());
    return 0;
}