#include "game_engine.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>

#include <algorithm>
#include <chrono>
#include <ctime>
#include <iostream>
#include <memory>
#include <vector>

#include "metadata.hpp"
#include "util/keybinds.hpp"
#include "layers/layers.hpp"
#include "layers/start_layer.hpp"
#include "layers/tutorial_layer.hpp"

void GameEngine::update(double deltaTime)
{
	for (const auto &layer : m_activeLayers)
	{
		layer->update(deltaTime);
	}
}

void GameEngine::render()
{
	for (const auto &layer : m_activeLayers)
	{
		layer->render();
	}
}

void initLayers();
std::int8_t GameEngine::init()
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
	initLayers();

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

		while (accumulator >= (double)1 / 60)
		{
			update(accumulator);
			accumulator -= (double)1 / 60;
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

void GameEngine::addLayer(std::unique_ptr<Layer> layer)
{
	layer->load();
	m_activeLayers.push_back(std::move(layer));
	sortLayers();
}

Layer* GameEngine::getLayer(std::int8_t index)
{
	return m_activeLayers.at(index).get();
}

Layer* GameEngine::getLayer(std::string name)
{
	auto it = std::find_if(
		m_activeLayers.begin(), 
		m_activeLayers.end(), [name](const std::unique_ptr<Layer>& a)
	{
		return a->getName() == name;
	});

	if (it == m_activeLayers.end())
		return nullptr;

	return it->get();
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
				std::uint32_t key = event.key.key;
				if (keybinds.count(key) > 0)
				{
					keybinds[key].pressed = true;
				}
				break;
			}
			case SDL_EVENT_KEY_UP:
			{
				if (!ge.isStarted)
				{
					if (event.key.key == SDLK_SPACE)
					{
						GameEngine::get().getLayer("StartLayer")->replace(std::make_unique<TutorialLayer>("TutorialLayer", 0));
					}
				}
				std::uint32_t key = event.key.key;
				if (keybinds.count(key) > 0)
				{
					keybinds.at(key).pressed = false;
				}
				break;
			}
		}
	}
}

void initLayers()
{
	GameEngine::get().addLayer(std::make_unique<StartLayer>("StartLayer", 0));
}

void sortLayers()
{
	std::sort(
			GameEngine::get().getActiveLayers().begin(), 
			GameEngine::get().getActiveLayers().end(),
		[](const auto& a, const auto& b)
		{
			return a->getZIndex() > b->getZIndex();
		});
}