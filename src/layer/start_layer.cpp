#include "layer/start_layer.hpp"

#include <SDL3_ttf/SDL_ttf.h>

#include <memory>

#include "game_engine.hpp"
#include "layer/tutorial_layer.hpp"

void StartLayer::load()
{
	GameEngine &ge = GameEngine::get();
	KeybindHandler::Keybind keybind;
	keybind.key = SDLK_SPACE;
	keybind.onKeyUp = [this]()
	{
		LayerHandler *lh = GameEngine::get().getLayerHandler();
		lh->replace(std::make_unique<TutorialLayer>(), this);
	};
	ge.getKeybindHandler()->addKeybind(
		std::make_unique<KeybindHandler::Keybind>(std::move(keybind)));
}

void StartLayer::unload()
{
	GameEngine &ge = GameEngine::get();
	ge.getKeybindHandler()->removeKeybind(ge.getKeybindHandler()->getKeybind(SDLK_SPACE));
}

void StartLayer::update(double deltaTime) {}

void StartLayer::render()
{
	GameEngine &ge = GameEngine::get();
	int windowW, windowH;
	SDL_GetWindowSize(ge.getWindow(), &windowW, &windowH);
	int x, y, w, h;
	{
		TTF_Text *text =
			TTF_CreateText(ge.getTextEngine(), ge.getFonts()->pixelify48, "Silvermoon", 0);
		TTF_GetTextSize(text, &w, &h);
		// TODO: replace with our version.
		SDL_Color color = { 255, 255, 255, 255 };
		TTF_SetTextColor(text, color.r, color.g, color.b, color.a);
		x = windowW / 2 - w / 2;
		y = 50;
		TTF_DrawRendererText(text, x, y);
		TTF_DestroyText(text);
	}
	{
		TTF_Text *text = TTF_CreateText(
			ge.getTextEngine(),
			ge.getFonts()->pixelify12,
			"Created by: Dylan Hogan",
			0);
		TTF_GetTextSize(text, &w, &h);
		// TODO: replace with our version.
		SDL_Color color = { 255, 255, 255, 255 };
		TTF_SetTextColor(text, color.r, color.g, color.b, color.a);
		x = windowW / 2 - w / 2;
		y = 100;
		TTF_DrawRendererText(text, x, y);
		TTF_DestroyText(text);
	}
	{
		TTF_Text *text = TTF_CreateText(
			ge.getTextEngine(),
			ge.getFonts()->pixelify24,
			"Press Space to Start!",
			0);
		TTF_GetTextSize(text, &w, &h);
		// TODO: replace with our version.
		SDL_Color color = { 255, 255, 255, 255 };
		TTF_SetTextColor(text, color.r, color.g, color.b, color.a);
		x = windowW / 2 - w / 2;
		y = windowH / 2 - h / 2;
		TTF_DrawRendererText(text, x, y);
		TTF_DestroyText(text);
	}
}