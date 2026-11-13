#include "silvermoon.hpp"

#include <cstdint>
#include <iostream>

#include "SDL3_mixer/SDL_mixer.h"
#include "game_engine.hpp"
#include "layer/start_menu.hpp"
#include "metadata.hpp"
#include "util/audio.hpp"
#include "util/types.hpp"

AssetID musicTrackID = 0;
MIX_Track *track;

uint8_t init()
{
	if (GameEngine::get().init(SILVERMOON_NAME) != 0)
	{
		std::cerr << "Error: Failed to create GameEngine!" << std::endl;
		return -1;
	}

	GameEngine &ge = GameEngine::get();

	// Load fonts
	Silvermoon::get().getFonts()->pixelify12 =
		ge.getAssetHandler()->add(Font::fromFile("assets/fonts/PixelifySans-Regular.ttf", 12));
	Silvermoon::get().getFonts()->pixelify24 =
		ge.getAssetHandler()->add(Font::fromFile("assets/fonts/PixelifySans-Regular.ttf", 24));
	Silvermoon::get().getFonts()->pixelify48 =
		ge.getAssetHandler()->add(Font::fromFile("assets/fonts/PixelifySans-Regular.ttf", 48));

	// Load Music
	musicTrackID = ge.getAssetHandler()->add(
		Audio::fromFile("assets/audio/music/leberch-background-ambient-511854.mp3"));
	
	ge.getAudioHandler()->play(musicTrackID);
	
	GameEngine::get().getLayerHandler()->add(std::make_unique<StartMenu>());
	return 0;
}