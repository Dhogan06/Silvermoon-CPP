#include "game_engine.hpp"

#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_video.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <chrono>
#include <cstddef>
#include <ctime>

#include "handler/audio_handler.hpp"
#include "util/log.hpp"

void GameEngine::update(double deltaTime)
{ getLayerHandler()->update(deltaTime); }

void GameEngine::render()
{
    getLayerHandler()->render();
    getRenderHandler()->render();
}

std::int8_t GameEngine::init(std::string windowName)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        dauigi::log::Log(
            dauigi::log::LogType::Error,
            std::format("SDL could not be initalized! \n    {}", SDL_GetError()));
        return -1;
    }
    dauigi::log::Log(dauigi::log::LogType::Info, "SDL video initalized!");

    if (!TTF_Init())
    {
        dauigi::log::Log(
            dauigi::log::LogType::Error,
            std::format("TTF could not be initialized! \n   {}", SDL_GetError()));
        return -1;
    }
    dauigi::log::Log(dauigi::log::LogType::Info, "TTF initalized!");

    if (!MIX_Init())
    {
        dauigi::log::Log(
            dauigi::log::LogType::Error,
            std::format("Error: MIX Could not be initialized! \n  {}", SDL_GetError()));
        return -1;
    }
    dauigi::log::Log(dauigi::log::LogType::Info, "MIX initalized!");

    m_window = SDL_CreateWindow(windowName.c_str(), 800, 600, 0);
    if (!m_window)
    {
        dauigi::log::Log(
            dauigi::log::LogType::Error,
            std::format("Error: Window could not be created! \n    {}", SDL_GetError()));
        return -1;
    }
    dauigi::log::Log(dauigi::log::LogType::Info, "Window created!");

    m_renderer = SDL_CreateRenderer(getWindow(), NULL);
    if (!m_renderer)
    {
        dauigi::log::Log(
            dauigi::log::LogType::Error,
            std::format("Renderer could not be created! \n    {}", SDL_GetError()));
        return -1;
    }
    dauigi::log::Log(dauigi::log::LogType::Info, "Renderer created!");

    if (!SDL_SetRenderVSync(getRenderer(), 1))
    {
        dauigi::log::Log(
            dauigi::log::LogType::Warning, std::format("Warning: Failed to enable VSnyc!"));
    }
    dauigi::log::Log(dauigi::log::LogType::Info, "Renderer vsync set!");

    m_textEngine = TTF_CreateRendererTextEngine(getRenderer());
    if (!m_textEngine)
    {
        dauigi::log::Log(
            dauigi::log::LogType::Error,
            std::format("Error: Text Engine could not be created! \n      {}", SDL_GetError()));
        return -1;
    }
    dauigi::log::Log(dauigi::log::LogType::Info, "Text engine created!");

    m_mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
    if (!m_mixer)
    {
        dauigi::log::Log(
            dauigi::log::LogType::Error,
            std::format("Error: Mixer could not be created! \n     {}", SDL_GetError()));
        return -1;
    }
    dauigi::log::Log(dauigi::log::LogType::Info, "Mixer Created!");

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
    m_assetHandler.unload();
    m_audioHandler.unload();
    // m_entityHandler.unload();
    // TODO: make unload functions for these handlers.
    // m_keybindHandler.unload();
    // m_layerHandler.unload();
    // m_renderHandler.unload();
    MIX_DestroyMixer(m_mixer);
    TTF_DestroyRendererTextEngine(getTextEngine());
    SDL_DestroyRenderer(getRenderer());
    SDL_DestroyWindow(getWindow());
    MIX_Quit();
    TTF_Quit();
    SDL_Quit();
}

void GameEngine::getWindowSize(int *w, int *h)
{ SDL_GetWindowSize(getWindow(), w, h); }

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
                if (ge.getKeybindHandler()->keyExists(key))
                {
                    if (ge.getKeybindHandler()->getKeybind(key)->onKeyDown)
                        ge.getKeybindHandler()->getKeybind(key)->onKeyDown();
                }
                break;
            }
            case SDL_EVENT_KEY_UP:
            {
                std::uint32_t key = event.key.key;
                if (ge.getKeybindHandler()->keyExists(key))
                {
                    if (ge.getKeybindHandler()->getKeybind(key)->onKeyUp)
                        ge.getKeybindHandler()->getKeybind(key)->onKeyUp();
                }
                break;
            }
        }
    }
}