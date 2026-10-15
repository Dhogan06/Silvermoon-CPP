#include <iostream>

#include "game_engine.hpp"

int main()
{
	if (GameEngine::get().init() != 0)
	{
		std::cerr << "Error: Failed to create GameEngine!" << std::endl;
	}

	GameEngine::get().loop();

	GameEngine::get().cleanup();

	return 0;
}
