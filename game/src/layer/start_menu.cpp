#include "layer/start_menu.hpp"

#include <SDL3_ttf/SDL_ttf.h>

#include <iostream>
#include <memory>

#include "SDL3/SDL_error.h"
#include "game_engine.hpp"
#include "silvermoon.hpp"
#include "util/identity.hpp"
#include "util/names.hpp"

struct
{
	TTF_Text *title;
	TTF_Text *creator;
	TTF_Text *start;
} text;

Color color = { 255, 255, 255, 255 };

void loadText()
{
	GameEngine &ge = GameEngine::get();
	Silvermoon &sm = Silvermoon::get();
	{
		std::string text_raw = "Silvermoon";

		Font *font = ge.getAssetHandler()->getAs<Font>(sm.getFonts()->pixelify48);
		if (!font)
		{
			std::cerr << "Error: Font could not be found!" << std::endl
					  << SDL_GetError() << std::endl;
			return;
		}

		text.title = TTF_CreateText(ge.getTextEngine(), font->get(), text_raw.c_str(), 0);
		TTF_SetTextColor(text.title, color.r, color.g, color.b, color.a);
	}
	{
		std::string text_raw = "Created by: Dhogan06";

		Font *font = ge.getAssetHandler()->getAs<Font>(sm.getFonts()->pixelify12);
		if (!font)
		{
			std::cerr << "Error: Font could not be found!" << std::endl
					  << SDL_GetError() << std::endl;
			return;
		}

		text.creator = TTF_CreateText(ge.getTextEngine(), font->get(), text_raw.c_str(), 0);
		TTF_SetTextColor(text.creator, color.r, color.g, color.b, color.a);
	}
	{
		std::string text_raw = "Press Space to Start!";

		Font *font = ge.getAssetHandler()->getAs<Font>(sm.getFonts()->pixelify24);
		if (!font)
		{
			std::cerr << "Error: Font could not be found!" << std::endl
					  << SDL_GetError() << std::endl;
			return;
		}

		text.start = TTF_CreateText(ge.getTextEngine(), font->get(), text_raw.c_str(), 0);
		TTF_SetTextColor(text.start, color.r, color.g, color.b, color.a);
	}
}

void unloadText()
{
	TTF_DestroyText(text.start);
	TTF_DestroyText(text.creator);
	TTF_DestroyText(text.title);
}

void StartMenu::load()
{
	GameEngine &ge = GameEngine::get();

	KeybindHandler::Keybind keybind;
	keybind.key = SDLK_SPACE;
	keybind.onKeyUp = [this]()
	{
		LayerHandler *lh = GameEngine::get().getLayerHandler();
		lh->disableLayer(getFirstWithName(lh->begin(), lh->end(), START_MENU_N)->get());
		lh->enableLayer(getFirstWithName(lh->begin(), lh->end(), TUTORIAL_0_N)->get());
	};
	ge.getKeybindHandler()->addKeybind(
		std::make_unique<KeybindHandler::Keybind>(std::move(keybind)));

	loadText();
}

void StartMenu::unload()
{
	GameEngine &ge = GameEngine::get();
	unloadText();
	ge.getKeybindHandler()->removeKeybind(ge.getKeybindHandler()->getKeybind(SDLK_SPACE));
}

void StartMenu::update(double deltaTime) {}

void StartMenu::render()
{
	GameEngine &ge = GameEngine::get();
	int windowW, windowH;
	ge.getWindowSize(&windowW, &windowH);
	int x, y, w, h;
	{
		TTF_GetTextSize(text.title, &w, &h);
		x = windowW / 2 - w / 2;
		y = 50;
		TTF_DrawRendererText(text.title, x, y);
	}
	{
		TTF_GetTextSize(text.creator, &w, &h);
		x = windowW / 2 - w / 2;
		y = 100;
		TTF_DrawRendererText(text.creator, x, y);
	}
	{
		TTF_GetTextSize(text.start, &w, &h);
		x = windowW / 2 - w / 2;
		y = windowH / 2 - h / 2;
		TTF_DrawRendererText(text.start, x, y);
	}
}