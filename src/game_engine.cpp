#include "game_engine.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <chrono>
#include <cstddef>
#include <ctime>
#include <iostream>

#include "SDL3/SDL_video.h"
#include "metadata.hpp"
#include "layer/start_layer.hpp"


// GameEngine
void GameEngine::update(double deltaTime)
{
	getLayerHandler()->handleRequests();
	getLayerHandler()->update(deltaTime);
	getEntityHandler()->update(deltaTime);
}

void GameEngine::render()
{
	getRenderHandler()->render();
	getLayerHandler()->render();
	getEntityHandler()->render();
}

std::int8_t GameEngine::init()
{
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

		m_window = SDL_CreateWindow(SILVERMOON_NAME, 800, 600, 0);
		if (!m_window)
		{
			std::cerr << "Error: Window could not be created!" << std::endl
					  << SDL_GetError() << std::endl;
			return -1;
		}

		m_renderer = SDL_CreateRenderer(getWindow(), NULL);
		if (!m_renderer)
		{
			std::cerr << "Error: Renderer could not be created!" << std::endl
					  << SDL_GetError() << std::endl;
			return -1;
		}
		if (!SDL_SetRenderVSync(getRenderer(), 1))
		{
			std::cerr << "Warning: Failed to enable VSnyc!" << std::endl;
		}

		m_textEngine = TTF_CreateRendererTextEngine(getRenderer());
		if (!m_textEngine)
		{
			std::cerr << "Error: Text Engine could not be created!" << std::endl
					  << SDL_GetError() << std::endl;
			return -1;
		}

		m_fonts.pixelify12 = TTF_OpenFont("assets/fonts/PixelifySans-Regular.ttf", 12);
		if (!m_fonts.pixelify12)
		{
			std::cerr << "Error: Font Could not be loaded!" << std::endl
					  << SDL_GetError() << std::endl;
			return -1;
		}

		m_fonts.pixelify24 = TTF_OpenFont("assets/fonts/PixelifySans-Regular.ttf", 24);
		if (!m_fonts.pixelify24)
		{
			std::cerr << "Error: Font Could not be loaded!" << std::endl
					  << SDL_GetError() << std::endl;
			return -1;
		}

		m_fonts.pixelify48 = TTF_OpenFont("assets/fonts/PixelifySans-Regular.ttf", 48);
		if (!m_fonts.pixelify48)
		{
			std::cerr << "Error: Font Could not be loaded!" << std::endl
					  << SDL_GetError() << std::endl;
			return -1;
		}
	}

	getLayerHandler()->add(std::make_unique<StartLayer>());

	std::srand(std::time({}));

	return 0;
}

void proccessEvents();
void GameEngine::loop()
{
	m_isRunning = true;

	auto LAST = std::chrono::high_resolution_clock::now();
	double deltaTime = 0;
	double accumulator = 0;

	while (isRunning())
	{
		auto NOW = std::chrono::high_resolution_clock::now();
		deltaTime = std::chrono::duration<double>(NOW - LAST).count();
		proccessEvents();

		accumulator += deltaTime;

		while (accumulator >= (double)1 / 60)
		{
			update(deltaTime);
			accumulator -= (double)1 / 60;
		}
		LAST = NOW;

		SDL_SetRenderDrawColor(getRenderer(), 0, 0, 0, 255);
		SDL_RenderClear(getRenderer());

		render();

		SDL_RenderPresent(getRenderer());
	}
}

void GameEngine::cleanup()
{
	TTF_CloseFont(getFonts()->pixelify12);
	TTF_CloseFont(getFonts()->pixelify24);
	TTF_CloseFont(getFonts()->pixelify48);
	TTF_DestroyRendererTextEngine(getTextEngine());
	SDL_DestroyRenderer(getRenderer());
	SDL_DestroyWindow(getWindow());
	TTF_Quit();
	SDL_Quit();
}

void GameEngine::getWindowSize(int *w, int *h)
{
	SDL_GetWindowSize(getWindow(), w, h);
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
				ge.setRunning(false);
				break;
			}
			case SDL_EVENT_KEY_DOWN:
			{
				std::uint32_t key = event.key.key;
				if (ge.getKeybindHandler()->keyExists(key))
				{
					if (ge.getKeybindHandler()->getKeybind(key)->onKeyDown)
						ge.getKeybindHandler()->getKeybind(key)->onKeyDown();
				}
				break;
			}
			case SDL_EVENT_KEY_UP:
			{
				std::uint32_t key = event.key.key;
				if (ge.getKeybindHandler()->keyExists(key))
				{
					if (ge.getKeybindHandler()->getKeybind(key)->onKeyUp)
						ge.getKeybindHandler()->getKeybind(key)->onKeyUp();
				}
				break;
			}
		}
	}
}