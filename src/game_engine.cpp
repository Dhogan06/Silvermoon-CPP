#include <iostream>
#include <random>
#include <ctime>
#include <chrono>

#include <SDL3/SDL.h>

#include "SDL3/SDL_render.h"
#include "metadata.hpp"
#include "game_engine.hpp"
#include "util/keybinds.hpp"


// Add these to your class or as global variables for testing
float posX = 100.0f;
float posY = 100.0f;
float size = 50.0f;
float speedX = 300.0f; // Pixels per second
float speedY = 200.0f; // Pixels per second

void GameEngine::update(double deltaTime)
{
    // Move the object smoothly based on deltaTime
    posX += speedX * static_cast<float>(deltaTime);
    posY += speedY * static_cast<float>(deltaTime);

    // Bounce off Left / Right edges (Window width = 800)
    if (posX < 0.0f)
    {
        posX = 0.0f;
        speedX = -speedX;
    }
    else if (posX + size > 800.0f)
    {
        posX = 800.0f - size;
        speedX = -speedX;
    }

    // Bounce off Top / Bottom edges (Window height = 600)
    if (posY < 0.0f)
    {
        posY = 0.0f;
        speedY = -speedY;
    }
    else if (posY + size > 600.0f)
    {
        posY = 600.0f - size;
        speedY = -speedY;
    }
}

void GameEngine::render()
{
    // Create an SDL_FRect (SDL3 uses floats for rendering coordinates)
    SDL_FRect rect;
    rect.x = posX;
    rect.y = posY;
    rect.w = size;
    rect.h = size;

    // Set draw color to Red (RGBA)
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

    // Draw the filled square
    SDL_RenderFillRect(renderer, &rect);
}

int GameEngine::init()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
	{
		std::cerr << "Error: SDL could not be initalized!" << std::endl
				  << SDL_GetError() << std::endl;
		return -1;
	}

	if (!TTF_Init())
	{
		std::cerr << "Error: TTF could not be initialized!" << std::endl
				  << SDL_GetError() << std::endl;
		return -1;
	}

	window = SDL_CreateWindow(SILVERMOON_NAME, 800, 600, 0);
	if (!window)
	{
		std::cerr << "Error: Window could not be created!" << std::endl
				  << SDL_GetError() << std::endl;
		return -1;
	}

	renderer = SDL_CreateRenderer(window, NULL);
	if (!renderer)
	{
		std::cerr << "Error: Renderer could not be created!" << std::endl
				  << SDL_GetError() << std::endl;
		return -1;
	}
    if (!SDL_SetRenderVSync(renderer, 1))
    {
        std::cerr << "Warning: Failed to enable VSnyc!" << std::endl;
    }

	textEngine = TTF_CreateRendererTextEngine(renderer);
	if (!textEngine)
	{
		std::cerr << "Error: Text Engine could not be created!" << std::endl
				  << SDL_GetError() << std::endl;
		return -1;
	}

	fonts.pixelify12 = TTF_OpenFont("assets/fonts/PixelifySans-Regular.ttf", 12);
	if (!fonts.pixelify12)
	{
		std::cerr << "Error: Font Could not be loaded!" << std::endl << SDL_GetError() << std::endl;
		return -1;
	}

	fonts.pixelify24 = TTF_OpenFont("assets/fonts/PixelifySans-Regular.ttf", 24);
	if (!fonts.pixelify24)
	{
		std::cerr << "Error: Font Could not be loaded!" << std::endl << SDL_GetError() << std::endl;
		return -1;
	}

	fonts.pixelify48 = TTF_OpenFont("assets/fonts/PixelifySans-Regular.ttf", 48);
	if (!fonts.pixelify48)
	{
		std::cerr << "Error: Font Could not be loaded!" << std::endl << SDL_GetError() << std::endl;
		return -1;
	}

    setupKeybinds();

	std::srand(std::time({}));

    return 0;
}

void proccessEvents();
void GameEngine::loop()
{
	isRunning = true;

    auto LAST = std::chrono::high_resolution_clock::now();
	double deltaTime = 0;
    double accumulator = 0;

	while (isRunning)
	{
        auto NOW = std::chrono::high_resolution_clock::now();
        deltaTime = std::chrono::duration<double>(NOW - LAST).count();
        proccessEvents();

        accumulator += deltaTime;

        while (accumulator >= (double)1/60)
        {
            update(accumulator);
            accumulator -= (double)1/60;
        }
        LAST = NOW;

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        render();
        
		SDL_RenderPresent(renderer);
	}
}

void GameEngine::cleanup()
{
    // delete player;
	TTF_CloseFont(fonts.pixelify12);
	TTF_CloseFont(fonts.pixelify24);
	TTF_CloseFont(fonts.pixelify48);
	TTF_DestroyRendererTextEngine(textEngine);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	TTF_Quit();
	SDL_Quit();
}

void proccessEvents()
{
    GameEngine &ge = GameEngine::get();
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
			case SDL_EVENT_QUIT:
			{
				GameEngine::get().isRunning = false;
				break;
			}
			case SDL_EVENT_KEY_DOWN:
			{
				unsigned int key = event.key.key;
				if (keybinds.count(key) > 0)
				{
					keybinds[key].pressed = true;
				}
				break;
			}
			case SDL_EVENT_KEY_UP:
			{
                // TODO: uncomment once active layers are added
				// if (!ge.isStarted)
				// {
				// 	if (event.key.key == SDLK_SPACE)
				// 	{
				// 		// activeLayers["Main"]->replace(std::make_unique<WorldLayer>());
				// 	}
				// }
				unsigned int key = event.key.key;
				if (keybinds.count(key) > 0)
				{
					keybinds.at(key).pressed = false;
				}
				break;
			}
		}
	}
}