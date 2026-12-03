#pragma once

#include <SDL3_mixer/SDL_mixer.h>
#include <memory.h>

#include <cstdint>

#include "handler/asset_handler.hpp"
#include "handler/audio_handler.hpp"
#include "handler/entity_handler.hpp"
#include "handler/keybind_handler.hpp"
#include "handler/layer_handler.hpp"
#include "handler/render_handler.hpp"

struct SDL_Window;
struct SDL_Renderer;
struct TTF_TextEngine;
struct TTF_Font;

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

	inline SDL_Window *const getWindow() { return m_window; }
	inline SDL_Renderer *const getRenderer() { return m_renderer; }
	inline TTF_TextEngine *const getTextEngine() { return m_textEngine; }
	inline MIX_Mixer *const getMixer() { return m_mixer; }

	inline AssetHandler *const getAssetHandler() { return &m_assetHandler; }
	inline AudioHandler *const getAudioHandler() { return &m_audioHandler; }
	inline EntityHandler *const getEntityHandler() { return &m_entityHandler; }
	inline KeybindHandler *const getKeybindHandler() { return &m_keybindHandler; }
	inline LayerHandler *const getLayerHandler() { return &m_layerHandler; }
	inline RenderHandler *const getRenderHandler() { return &m_renderHandler; }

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
	inline auto *const getWorldBounds() { return &m_worldBounds; }

   private:
	Rect m_worldBounds;
	// Graphic Context
	SDL_Window *m_window = nullptr;
	SDL_Renderer *m_renderer = nullptr;
	TTF_TextEngine *m_textEngine = nullptr;
	MIX_Mixer *m_mixer = nullptr;
	// Handlers
	AssetHandler m_assetHandler = AssetHandler();
	AudioHandler m_audioHandler = AudioHandler();
	EntityHandler m_entityHandler = EntityHandler();
	KeybindHandler m_keybindHandler = KeybindHandler();
	LayerHandler m_layerHandler = LayerHandler();
	RenderHandler m_renderHandler = RenderHandler();
	bool m_isRunning = false;
	GameEngine() = default;
};