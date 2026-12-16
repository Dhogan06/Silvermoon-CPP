#pragma once

#include <unordered_map>

#include "util/types.hpp"

struct MIX_Track;

class AudioHandler
{
   public:
	AudioHandler() = default;
	~AudioHandler() = default;

	AudioHandler(const AudioHandler &) = delete;
	AudioHandler &operator=(const AudioHandler &) = delete;
	AudioHandler(AudioHandler &&) = delete;
	AudioHandler &operator=(AudioHandler &&) = delete;

	void unload();

	void play(AssetID audio);
	void pause(AssetID audio);
	void stop(AssetID audio);

   private:
	std::unordered_map<AssetID, MIX_Track *> m_tracks;
};