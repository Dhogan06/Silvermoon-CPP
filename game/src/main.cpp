// #include <cassert>
#include "game_engine.hpp"
#include "silvermoon.hpp"

int main()
{
	init();

	GameEngine::get().loop();

	GameEngine::get().cleanup();

	return 0;
}
