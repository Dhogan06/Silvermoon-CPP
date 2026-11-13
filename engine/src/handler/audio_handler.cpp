#include "handler/audio_handler.hpp"
#include "SDL3_mixer/SDL_mixer.h"
#include "game_engine.hpp"

void AudioHandler::unload()
{
    for (auto &[id, track] : m_tracks)
    {
        MIX_DestroyTrack(track);
    }
}

void AudioHandler::play(AssetID audioID)
{
    GameEngine &ge = GameEngine::get();
    Audio *audio = ge.getAssetHandler()->getAs<Audio>(audioID);
    MIX_Track *track = MIX_CreateTrack(ge.getMixer());
    m_tracks.emplace(audioID, track);
    MIX_PlayAudio(ge.getMixer(), audio->get());
}

void AudioHandler::pause(AssetID audio)
{
    GameEngine &ge = GameEngine::get();
    MIX_Track *track = m_tracks.at(audio);
    MIX_PauseTrack(track);
}

void AudioHandler::stop(AssetID audio)
{
    GameEngine &ge = GameEngine::get();
    MIX_Track *track = m_tracks.at(audio);
    MIX_StopTrack(track, 0);
}