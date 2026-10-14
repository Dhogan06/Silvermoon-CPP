#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_haptic.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <time.h>

#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <iterator>
#include <memory>
#include <ostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "SDL3/SDL_keycode.h"
#include "entity/player.hpp"
#include "entity/enemy.hpp"
#include "layers/layers.hpp"
#include "tile/tile.hpp"
#include "util/keybinds.hpp"
#include "util/context.hpp"
#include "metadata.hpp"

bool isStarted;
Context& context = Context::get();
TTF_TextEngine *textEngine;
TTF_Font *pixelify12;
TTF_Font *pixelify24;
TTF_Font *pixelify48;

int health = 100;

std::shared_ptr<Tile> map[50][50];
Enemy *enemy1 = new Enemy(200, 250);
Enemy *enemy2 = new Enemy(100, 150);
Enemy *enemy3 = new Enemy(250, 100);
Player *player = new Player(50, 50);

class StartMenuLayer : public Layer
{
   public:
	StartMenuLayer()
		: Layer()
	{
	}
	~StartMenuLayer() override {}
	void update(double deltaTime) override {}
	void render() override
	{
		{
			int x, y, w, h;
			TTF_Text *text = TTF_CreateText(textEngine, pixelify48, "Silvermoon", 0);
			TTF_GetTextSize(text, &w, &h);
			SDL_Color color = { 255, 255, 255, 255 };
			TTF_SetTextColor(text, color.r, color.g, color.b, color.a);
			x = context.getWindowContext().width / 2 - w / 2;
			y = 50;
			TTF_DrawRendererText(text, x, y);
			TTF_DestroyText(text);
		}
		{
			int x, y, w, h;
			TTF_Text *text = TTF_CreateText(textEngine, pixelify12, "Created by: Dylan Hogan", 0);
			TTF_GetTextSize(text, &w, &h);
			SDL_Color color = { 255, 255, 255, 255 };
			TTF_SetTextColor(text, color.r, color.g, color.b, color.a);
			x = context.getWindowContext().width / 2 - w / 2;
			y = 100;
			TTF_DrawRendererText(text, x, y);
			TTF_DestroyText(text);
		}
		{
			int x, y, w, h;
			TTF_Text *text = TTF_CreateText(textEngine, pixelify24, "Press Space to Start!", 0);
			TTF_GetTextSize(text, &w, &h);
			SDL_Color color = { 255, 255, 255, 255 };
			TTF_SetTextColor(text, color.r, color.g, color.b, color.a);
			x = context.getWindowContext().width / 2 - w / 2;
			y = context.getWindowContext().height / 2 - h / 2;
			TTF_DrawRendererText(text, x, y);
			TTF_DestroyText(text);
		}
	}

   private:
	float m_timer;
};

class UILayer : public Layer
{
   public:
	void update(double deltaTime) override {}
	void render() override
	{
		{
			SDL_FRect rect = { 50, 50, 200, 20 };
			SDL_Color color = { 255, 0, 0, 255 };
			SDL_SetRenderDrawColor(context.getWindowContext().renderer, color.r, color.g, color.g, color.a);
			SDL_RenderFillRect(context.getWindowContext().renderer, &rect);
		}
		{
			int w = 200 * health / 100;
			SDL_FRect rect = { 50, 50, (float)w, 20 };
			SDL_Color color = { 0, 255, 0, 255 };
			SDL_SetRenderDrawColor(context.getWindowContext().renderer, color.r, color.g, color.b, color.a);
			SDL_RenderFillRect(context.getWindowContext().renderer, &rect);
		}
	}
};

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
		enemy1->update(deltaTime);
		enemy2->update(deltaTime);
		enemy3->update(deltaTime);
		player->update(deltaTime);
	}
	void render() override
	{
		// for (int y = 0; y < std::size(map); y++)
		// {
		//     for (int x = 0; x < std::size(map[y]); x++)
		//     {
		//         map[y][x]->render();
		//     }
		// }
		enemy1->render(context.getWindowContext().renderer);
		enemy2->render(context.getWindowContext().renderer);
		enemy3->render(context.getWindowContext().renderer);
		player->render(context.getWindowContext().renderer);
	}
};

void setupLayers()
{
	activeLayers["Main"] = std::make_unique<StartMenuLayer>();
}

void setupMap()
{
	for (int y = 0; y < std::size(map); y++)
	{
		for (int x = 0; x < std::size(map[y]); x++)
		{
			std::shared_ptr<Tile> tile = std::make_shared<Tile>(32 * x, 32 * y);
			if ((y + x) % 2 == 0)
			{
				tile->setColor(SDL_Color{ .r = 0, .g = 255, .b = 0, .a = 0 });
			}
			else
			{
				tile->setColor(SDL_Color{ .r = 0, .g = 0, .b = 255, .a = 0 });
			}

			map[y][x] = tile;
		}
	}
}

void proccessEvents()
{
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
			case SDL_EVENT_QUIT:
			{
				context.getWindowContext().isRunning = false;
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
				if (!isStarted)
				{
					if (event.key.key == SDLK_SPACE)
					{
						activeLayers["UI"] = std::make_unique<UILayer>();
						activeLayers["Main"]->replace(std::make_unique<WorldLayer>());
					}
				}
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

int main(
	int argc,
	char *argv[])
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

	context.getWindowContext().window = SDL_CreateWindow(SILVERMOON_NAME, context.getWindowContext().width, context.getWindowContext().height, 0);
	if (!context.getWindowContext().window)
	{
		std::cerr << "Error: Window could not be created!" << std::endl
				  << SDL_GetError() << std::endl;
		return -1;
	}

	context.getWindowContext().renderer = SDL_CreateRenderer(context.getWindowContext().window, NULL);
	if (!context.getWindowContext().renderer)
	{
		std::cerr << "Error: Renderer could not be created!" << std::endl
				  << SDL_GetError() << std::endl;
		return -1;
	}

	textEngine = TTF_CreateRendererTextEngine(context.getWindowContext().renderer);
	if (!textEngine)
	{
		std::cerr << "Error: Text Engine could not be created!" << std::endl
				  << SDL_GetError() << std::endl;
		return -1;
	}

	pixelify12 = TTF_OpenFont("assets/fonts/PixelifySans-Regular.ttf", 12);
	if (!pixelify12)
	{
		std::cerr << "Error: Font Could not be loaded!" << std::endl << SDL_GetError() << std::endl;
		return -1;
	}

	pixelify24 = TTF_OpenFont("assets/fonts/PixelifySans-Regular.ttf", 24);
	if (!pixelify24)
	{
		std::cerr << "Error: Font Could not be loaded!" << std::endl << SDL_GetError() << std::endl;
		return -1;
	}

	pixelify48 = TTF_OpenFont("assets/fonts/PixelifySans-Regular.ttf", 48);
	if (!pixelify48)
	{
		std::cerr << "Error: Font Could not be loaded!" << std::endl << SDL_GetError() << std::endl;
		return -1;
	}

	std::srand(std::time({}));

	setupKeybinds();
	setupMap();
	setupLayers();
	
	auto LAST = std::chrono::high_resolution_clock::now();
	double deltaTime = 0;

	context.getWindowContext().isRunning = true;
	while (context.getWindowContext().isRunning)
	{
		auto NOW = std::chrono::high_resolution_clock::now();
		deltaTime = std::chrono::duration<double>(NOW - LAST).count();

		proccessEvents();

		SDL_SetRenderDrawColor(context.getWindowContext().renderer, 0, 0, 0, 255);
		SDL_RenderClear(context.getWindowContext().renderer);

		for (const auto &[_, layer] : activeLayers)
		{
			layer->update(deltaTime);
			layer->render();
		}

		SDL_RenderPresent(context.getWindowContext().renderer);
		LAST = NOW;
	}

	delete enemy1;
	delete enemy2;
	delete enemy3;
	delete player;
	TTF_CloseFont(pixelify12);
	TTF_CloseFont(pixelify24);
	TTF_CloseFont(pixelify48);
	TTF_DestroyRendererTextEngine(textEngine);
	SDL_DestroyRenderer(context.getWindowContext().renderer);
	SDL_DestroyWindow(context.getWindowContext().window);
	TTF_Quit();
	SDL_Quit();
	return 0;
}
