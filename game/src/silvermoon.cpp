#include "silvermoon.hpp"

#include <cstdint>
#include <memory>

#include "entity/component/player_input.hpp"
#include "entity/component/render.hpp"
#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "game_engine.hpp"
#include "handler/layer_handler.hpp"
#include "layer/start_menu.hpp"
#include "layer/tutorial_0.hpp"
#include "layer/tutorial_1.hpp"
#include "metadata.hpp"
#include "util/color.hpp"
#include "util/identity.hpp"
#include "util/log.hpp"
#include "util/names.hpp"
#include "util/rect.hpp"

uint8_t init()
{
    if (GameEngine::get().init(SILVERMOON_NAME) != 0)
    {
        dauigi::log::Log(dauigi::log::LogType::Error, "Couldn't initialize game engine!");
        return -1;
    }

    GameEngine &ge = GameEngine::get();
    LayerHandler *layerHandler = ge.getLayerHandler();

    // Load fonts
    fonts.pixelify12 =
        ge.getAssetHandler()->add(Font::fromFile("assets/fonts/PixelifySans-Regular.ttf", 12));
    fonts.pixelify24 =
        ge.getAssetHandler()->add(Font::fromFile("assets/fonts/PixelifySans-Regular.ttf", 24));
    fonts.pixelify48 =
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

    layerHandler->enableLayer(
        dauigi::identity::getFirstWithName(layerHandler->begin(), layerHandler->end(), START_MENU_N)->get());

    return 0;
}

std::unique_ptr<Entity> createPlayer(Layer &parentLayer)
{
    std::unique_ptr<Entity> player = std::make_unique<Entity>(parentLayer);
    player->addComponent<Transform>(Rect{0, 0, 32, 32});
    player->addComponent<Render>(Color{255, 0, 0, 255});
    player->addComponent<PlayerInput>();
    player->name = PLAYER_N;
    return std::move(player);
}