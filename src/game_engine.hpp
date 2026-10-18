#pragma once

#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <memory.h>

#include <algorithm>
#include <cstdint>
#include <functional>
#include <memory>
#include <queue>
#include <string>
#include <variant>
#include <vector>

#include "entity/entity.hpp"
#include "layer/layer.hpp"

class EntityHandler
{
   public:
	void load();
	void unload();
	void update(double deltaTime);
	void render();

	void add(std::unique_ptr<Entity> entity);
	void remove(Entity *);
	void get(uint32_t index);

   private:
	std::vector<std::unique_ptr<Entity>> entities;
};

class LayerHandler
{
   public:
	void update(double deltaTime);
	void render();

	void add(std::unique_ptr<Layer> layer);
	void remove(Layer *layer);
	void replace(
		std::unique_ptr<Layer> new_layer,
		Layer *old_layer);

	void handleRequests();

	Layer *getLayer(std::uint8_t index);
	Layer *getLayer(std::string name);

	inline std::vector<std::unique_ptr<Layer>> *const getActiveLayers() { return &m_activeLayers; }

   private:
	struct AddRequest
	{
		std::unique_ptr<Layer> layer;
	};
	struct RemoveRequest
	{
		Layer *layer;
	};
	struct ReplaceRequest
	{
		std::unique_ptr<Layer> new_layer;
		Layer *old_layer;
	};
	std::queue<std::variant<AddRequest, RemoveRequest, ReplaceRequest>> m_requests;
	std::vector<std::unique_ptr<Layer>> m_activeLayers;
};

class KeybindHandler
{
   public:
	struct Keybind
	{
		std::uint32_t key;
		std::function<void()> onKeyDown;
		std::function<void()> onKeyUp;
	};
	inline void addKeybind(std::unique_ptr<Keybind> keybind)
	{
		m_keybinds.push_back(std::move(keybind));
	}
	inline void removeKeybind(Keybind *keybind)
	{
		std::erase_if(
			m_keybinds,
			[keybind](const std::unique_ptr<Keybind> &keybind1)
			{ return keybind->key == keybind1->key; });
	}
	inline bool keyExists(std::uint32_t key)
	{
		return std::any_of(
			m_keybinds.begin(),
			m_keybinds.end(),
			[key](const std::unique_ptr<Keybind> &keybind) { return key == keybind->key; });
	}
	inline Keybind *getKeybind(std::uint32_t key)
	{
		auto keybind = std::find_if(
			m_keybinds.begin(),
			m_keybinds.end(),
			[key](const std::unique_ptr<Keybind> &keybind) { return key == keybind->key; });

		if (keybind == m_keybinds.end()) return nullptr;

		return keybind->get();
	}

   private:
	std::vector<std::unique_ptr<Keybind>> m_keybinds;
};

class RenderHandler
{
   public:
	struct RenderJob
	{
		float x = 0, y = 0, w = 0, h = 0;
		std::variant<SDL_Color, SDL_Texture *> sprite;
		Layer *parentLayer = nullptr;
		std::uint8_t zIndexOffset = 0;
	};

	void render();

	inline void registerJob(RenderJob &job) { m_jobs.push_back(job); }
	inline void setRenderReference(Entity *entity) { m_renderRef = entity; }
	inline void setRenderReference(
		float x,
		float y)
	{
		m_renderRef = RenderRefPos{ x, y };
	}
	inline void setOffset(
		float x,
		float y)
	{
		offset.x = x;
		offset.y = y;
	}

   private:
	struct RenderRefPos
	{
		float x;
		float y;
	};
	struct
	{
		float x;
		float y;
	} offset;
	std::vector<RenderJob> m_jobs;
	std::variant<RenderRefPos, Entity *> m_renderRef;
};

class GameEngine
{
   public:
	static GameEngine &get()
	{
		static GameEngine instance;
		return instance;
	}

	GameEngine(const GameEngine &) = delete;
	void operator=(const GameEngine &) = delete;

	void update(double deltaTime);
	void render();

	std::int8_t init();
	void loop();
	void cleanup();

	inline auto const getFonts() { return &m_fonts; }

	inline SDL_Window *getWindow() { return m_window; }
	inline SDL_Renderer *getRenderer() { return m_renderer; }
	inline TTF_TextEngine *getTextEngine() { return m_textEngine; }

	inline LayerHandler *getLayerHandler() { return &m_layerHandler; }
	inline RenderHandler *getRenderHandler() { return &m_renderHandler; }
	inline KeybindHandler *getKeybindHandler() { return &m_keybindHandler; }

	inline bool const isRunning() { return m_isRunning; }
	inline void setRunning(bool isRunning) { m_isRunning = isRunning; }
	inline bool const isStarted() { return m_isStarted; }
	inline void setStarted(bool isStarted) { m_isStarted = isStarted; }

   private:
	struct
	{
		TTF_Font *pixelify12 = nullptr;
		TTF_Font *pixelify24 = nullptr;
		TTF_Font *pixelify48 = nullptr;
	} m_fonts;
	SDL_Window *m_window = nullptr;
	SDL_Renderer *m_renderer = nullptr;
	TTF_TextEngine *m_textEngine = nullptr;
	LayerHandler m_layerHandler = LayerHandler();
	RenderHandler m_renderHandler = RenderHandler();
	KeybindHandler m_keybindHandler = KeybindHandler();
	bool m_isStarted = false;
	bool m_isRunning = false;
	GameEngine() = default;
};