#pragma once

#include <memory.h>

#include <algorithm>
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

#include "handler/asset_handler.hpp"
#include "handler/entity_handler.hpp"
#include "handler/layer_handler.hpp"
#include "handler/render_handler.hpp"

struct SDL_Window;
struct SDL_Renderer;
struct TTF_TextEngine;
struct TTF_Font;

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

	std::int8_t init(std::string windowName);
	void loop();
	void cleanup();

	void getWindowSize(
		int *w,
		int *h);

	inline auto const getFonts() { return &m_fonts; }

	inline SDL_Window *getWindow() { return m_window; }
	inline SDL_Renderer *getRenderer() { return m_renderer; }
	inline TTF_TextEngine *getTextEngine() { return m_textEngine; }

	inline RenderHandler *getRenderHandler() { return &m_renderHandler; }
	inline KeybindHandler *getKeybindHandler() { return &m_keybindHandler; }
	inline AssetHandler *getAssetHandler() { return &m_assetHandler; }
	inline LayerHandler *getLayerHandler() { return &m_layerHandler; }
	inline EntityHandler *getEntityHandler() { return &m_entityHandler; }

	inline bool const isRunning() { return m_isRunning; }
	inline void setRunning(bool isRunning) { m_isRunning = isRunning; }

	inline void setWorldBounds(
		float x,
		float y,
		float w,
		float h)
	{
		m_worldBounds.x = x;
		m_worldBounds.y = y;
		m_worldBounds.w = w;
		m_worldBounds.h = h;
	}
	inline auto *getWorldBounds() { return &m_worldBounds; }

   private:
	struct
	{
		TTF_Font *pixelify12 = nullptr;
		TTF_Font *pixelify24 = nullptr;
		TTF_Font *pixelify48 = nullptr;
	} m_fonts;
	struct
	{
		float x = 0;
		float y = 0;
		float w = 0;
		float h = 0;
	} m_worldBounds;
	// Graphic Context
	SDL_Window *m_window = nullptr;
	SDL_Renderer *m_renderer = nullptr;
	TTF_TextEngine *m_textEngine = nullptr;
	// Handlers
	RenderHandler m_renderHandler = RenderHandler();
	KeybindHandler m_keybindHandler = KeybindHandler();
	AssetHandler m_assetHandler = AssetHandler();
	LayerHandler m_layerHandler = LayerHandler();
	EntityHandler m_entityHandler = EntityHandler();
	bool m_isRunning = false;
	GameEngine() = default;
};