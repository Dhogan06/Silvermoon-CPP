#include "game_engine.hpp"

#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_video.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <chrono>
#include <cstddef>
#include <ctime>
#include <iostream>
#include "handler/audio_handler.hpp"

void GameEngine::update(double deltaTime)
{
	getLayerHandler()->update(deltaTime);
	getEntityHandler()->update(deltaTime);
}

void GameEngine::render()
{
	getLayerHandler()->render();
	getEntityHandler()->render();
	getRenderHandler()->render();
}

std::int8_t GameEngine::init(std::string windowName)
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

	if (!MIX_Init())
	{
		std::cerr << "Error: MIX Could not be initialized!" << std::endl
				  << SDL_GetError() << std::endl;
		return -1;
	}

	m_window = SDL_CreateWindow(windowName.c_str(), 800, 600, 0);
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

	m_mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
	if (!m_mixer)
	{
		std::cerr << "Error: Mixer could not be created!" << std::endl
				  << SDL_GetError() << std::endl;
		return -1;
	}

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
	m_assetHandler.unload();
	m_audioHandler.unload();
	m_entityHandler.unload();
	// TODO: make unload functions for these handlers.
	// m_keybindHandler.unload();
	// m_layerHandler.unload();
	// m_renderHandler.unload();
	MIX_DestroyMixer(m_mixer);
	TTF_DestroyRendererTextEngine(getTextEngine());
	SDL_DestroyRenderer(getRenderer());
	SDL_DestroyWindow(getWindow());
	MIX_Quit();
	TTF_Quit();
	SDL_Quit();
}

void GameEngine::getWindowSize(
	int *w,
	int *h)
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