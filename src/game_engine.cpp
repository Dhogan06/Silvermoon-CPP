#include "game_engine.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <ctime>
#include <iostream>
#include <memory>
#include <variant>

#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "layer/hud_layer.hpp"
#include "layer/layer.hpp"
#include "layer/start_layer.hpp"
#include "layer/tutorial_layer.hpp"
#include "metadata.hpp"
#include "util/keybinds.hpp"

// EntityHandler
void EntityHandler::load() {}

void EntityHandler::unload() {}

void EntityHandler::update(double deltaTime) {}

void EntityHandler::render() {}

void EntityHandler::add(std::unique_ptr<Entity> entity) {}

void EntityHandler::remove(Entity *entity) {}

void EntityHandler::get(uint32_t index) {}

// LayerHandler
void LayerHandler::update(double deltaTime)
{
	for (std::unique_ptr<Layer> &layer : *getActiveLayers())
	{
		layer->update(deltaTime);
	}
}

void LayerHandler::render()
{
	for (std::unique_ptr<Layer> &layer : *getActiveLayers())
	{
		layer->render();
	}
}

void LayerHandler::add(std::unique_ptr<Layer> layer)
{
	AddRequest request;
	request.layer = std::move(layer);
	m_requests.emplace(std::move(request));
}

void LayerHandler::remove(Layer *layer)
{
	RemoveRequest request;
	request.layer = layer;
	m_requests.emplace(std::move(request));
}

void LayerHandler::replace(
	std::unique_ptr<Layer> new_layer,
	Layer *old_layer)
{
	ReplaceRequest request;
	request.new_layer = std::move(new_layer);
	request.old_layer = old_layer;
	m_requests.emplace(std::move(request));
}

void LayerHandler::handleRequests()
{
	while (!m_requests.empty())
	{
		auto request = std::move(m_requests.front());
		m_requests.pop();

		if (AddRequest *req = std::get_if<AddRequest>(&request))
		{
			req->layer->load();
			m_activeLayers.push_back(std::move(req->layer));
			continue;
		}
		if (RemoveRequest *req = std::get_if<RemoveRequest>(&request))
		{
			if (!req->layer) continue;
			auto it = std::find_if(
				m_activeLayers.begin(),
				m_activeLayers.end(),
				[req](const std::unique_ptr<Layer> &slot) { return slot.get() == req->layer; });

			if (it == m_activeLayers.end()) continue;
			(*it)->unload();
			it->reset();
			continue;
		}
		if (ReplaceRequest *req = std::get_if<ReplaceRequest>(&request))
		{
			auto it = std::find_if(
				m_activeLayers.begin(),
				m_activeLayers.end(),
				[req](const std::unique_ptr<Layer> &slot) { return slot.get() == req->old_layer; });

			if (it == m_activeLayers.end()) continue;
			req->new_layer->load();
			std::swap(req->new_layer, *it);
			req->new_layer->unload();
			continue;
		}
	}
	std::erase_if(m_activeLayers, [](const std::unique_ptr<Layer> &layer) { return !layer; });
}

Layer *LayerHandler::getLayer(std::uint8_t index)
{
	return getActiveLayers()->at(index).get();
}

Layer *LayerHandler::getLayer(std::string name)
{
	auto it = std::find_if(
		getActiveLayers()->begin(),
		getActiveLayers()->end(),
		[name](const std::unique_ptr<Layer> &layer) { return layer->getName() == name; });

	if (it == getActiveLayers()->end()) return nullptr;

	return it->get();
}

// RenderHandler
void RenderHandler::render()
{
	GameEngine &ge = GameEngine::get();
	if (m_jobs.empty()) return;
	std::sort(
		m_jobs.begin(),
		m_jobs.end(),
		[](RenderJob &jobA, RenderJob &jobB)
		{
			if (jobA.layerZIndex != jobB.layerZIndex) return jobA.layerZIndex > jobB.layerZIndex;
			return jobA.y < jobB.y;
		});
	while (!m_jobs.empty())
	{
		RenderJob job = m_jobs.back();
		m_jobs.pop_back();
		// if () continue;
		struct
		{
			int x;
			int y;
		} ref;
		if (Entity **entity = std::get_if<Entity *>(&m_renderRef))
		{
			TransformData td = (*entity)->getComponent<Transform>()->getTransformData();
			ref.x = td.x;
			ref.y = td.y;
		}
		else if (RenderRefPos *rrp = std::get_if<RenderRefPos>(&m_renderRef))
		{
			ref.x = rrp->x;
			ref.y = rrp->y;
		}
		float x, y;
		if (ref.x < offset.x)
		{
			ref.x = offset.x;
		}
		if (ref.y < offset.y)
		{
			ref.y = offset.y;
		}
		x = job.x - ref.x + offset.x;
		y = job.y - ref.y + offset.y;

		SDL_FRect rect{ x, y, job.w, job.h };
		if (SDL_Color *color = std::get_if<SDL_Color>(&job.sprite))
		{
			SDL_SetRenderDrawColor(ge.getRenderer(), color->r, color->g, color->b, color->a);
			SDL_RenderFillRect(ge.getRenderer(), &rect);
		}
		else if (SDL_Texture **texture = std::get_if<SDL_Texture *>(&job.sprite))
		{
			SDL_RenderTexture(ge.getRenderer(), *texture, NULL, &rect);
		}
	}
}

// GameEngine
void GameEngine::update(double deltaTime)
{
	getLayerHandler()->handleRequests();
	getLayerHandler()->update(deltaTime);
}

void GameEngine::render()
{
	getLayerHandler()->render();
	getRenderHandler()->render();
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

	setupKeybinds();
	getLayerHandler()->add(std::make_unique<HUDLayer>());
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
				if (keybinds.count(key) > 0)
				{
					keybinds[key].pressed = true;
				}
				break;
			}
			case SDL_EVENT_KEY_UP:
			{
				if (!ge.isStarted())
				{
					if (event.key.key == SDLK_SPACE)
					{
						LayerHandler *lh = GameEngine::get().getLayerHandler();
						lh->replace(
							std::make_unique<TutorialLayer>("TutorialLayer", 5),
							lh->getLayer("StartLayer"));
						ge.setStarted(true);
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