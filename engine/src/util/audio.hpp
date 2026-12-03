#pragma once

#include <string>
#include <utility>

struct MIX_Audio;

struct Audio
{
	Audio() = default;
	~Audio() { reset(); }

	explicit Audio(MIX_Audio *audio)
		: m_audio(audio)
	{
	}

	Audio(const Audio &) = delete;
	Audio &operator=(const Audio &) = delete;

	Audio(Audio &&other) noexcept
		: m_audio(
			  std::exchange(
				  other.m_audio,
				  nullptr))
	{
	}

	Audio &operator=(Audio &&other) noexcept 
    {
        if (this != &other)
        {
            reset();
            m_audio = std::exchange(other.m_audio, nullptr);
        }
        return *this;
    }

	static Audio fromFile(std::string path);

	void reset(MIX_Audio *audio = nullptr);
	MIX_Audio *release() { return std::exchange(m_audio, nullptr); }
	MIX_Audio *get() const { return m_audio; }

	explicit operator bool() const { return m_audio; }

   private:
	MIX_Audio *m_audio = nullptr;
};