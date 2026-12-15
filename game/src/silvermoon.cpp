#include "silvermoon.hpp"

#include <cstdint>
#include <iostream>

#include "SDL3_mixer/SDL_mixer.h"
#include "game_engine.hpp"
#include "handler/layer_handler.hpp"
#include "layer/hud.hpp"
#include "layer/start_menu.hpp"
#include "layer/tutorial_0.hpp"
#include "layer/tutorial_1.hpp"
#include "metadata.hpp"
#include "util/audio.hpp"
#include "util/identity.hpp"
#include "util/names.hpp"
#include "util/types.hpp"

struct
{
    AssetID id1 = 0;
    AssetID id2 = 0;
} music;

MIX_Track *track;

void initLayers() {}

uint8_t init()
{
    if (GameEngine::get().init(SILVERMOON_NAME) != 0)
    {
        std::cerr << "Error: Failed to create GameEngine!" << std::endl;
        return -1;
    }

    GameEngine &ge = GameEngine::get();
    LayerHandler *layerHandler = ge.getLayerHandler();

    // Load fonts
    Silvermoon::get().getFonts()->pixelify12 =
        ge.getAssetHandler()->add(Font::fromFile("assets/fonts/PixelifySans-Regular.ttf", 12));
    Silvermoon::get().getFonts()->pixelify24 =
        ge.getAssetHandler()->add(Font::fromFile("assets/fonts/PixelifySans-Regular.ttf", 24));
    Silvermoon::get().getFonts()->pixelify48 =
        ge.getAssetHandler()->add(Font::fromFile("assets/fonts/PixelifySans-Regular.ttf", 48));

    // Load Music
    music.id1 = ge.getAssetHandler()->add(
        Audio::fromFile("assets/audio/music/leberch-background-ambient-511854.mp3"));
    music.id2 = ge.getAssetHandler()->add(
        Audio::fromFile("assets/audio/music/glebator-cinematic-inspiring-513472.mp3"));

    ge.getAudioHandler()->play(music.id2);

    layerHandler->registerLayer(std::make_unique<StartMenu>());
    layerHandler->registerLayer(std::make_unique<Tutorial_0>());
    layerHandler->registerLayer(std::make_unique<Tutorial_1>());
    layerHandler->registerLayer(std::make_unique<HUD>());

    layerHandler->enableLayer(
        getFirstWithName(layerHandler->begin(), layerHandler->end(), START_MENU_N)->get());

    return 0;
}