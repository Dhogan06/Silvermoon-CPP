#include "util/audio.hpp"

#include <SDL3_mixer/SDL_mixer.h>

#include <format>

#include "SDL3/SDL_error.h"
#include "game_engine.hpp"
#include "util/log.hpp"

Audio Audio::fromFile(std::string path)
{
    MIX_Mixer *mixer = GameEngine::get().getMixer();
    MIX_Audio *audio = MIX_LoadAudio(mixer, path.c_str(), false);
    if (!audio)
    {
        dauigi::log::Log(
            dauigi::log::LogType::Error,
            std::format("Failed to load audio '{}': \n	{}", path, SDL_GetError()));
    }
    return Audio(audio);
}

void Audio::reset(MIX_Audio *audio)
{
    if (m_audio)
        MIX_DestroyAudio(m_audio);
    m_audio = audio;
}