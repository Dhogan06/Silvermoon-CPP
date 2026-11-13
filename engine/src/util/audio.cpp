#include "util/audio.hpp"
#include "SDL3_mixer/SDL_mixer.h"
#include "game_engine.hpp"

Audio Audio::fromFile(std::string path)
{
    MIX_Mixer *mixer = GameEngine::get().getMixer();
    return Audio(MIX_LoadAudio(mixer, path.c_str(), false));
}

void Audio::reset(MIX_Audio *audio)
{
    if (m_audio) MIX_DestroyAudio(m_audio);
    m_audio = audio;
}