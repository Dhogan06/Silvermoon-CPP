#pragma once
#include <SDL3/SDL.h>

#include <cstdint>
#include <unordered_map>

struct Keybind
{
	bool pressed = false;
	std::uint32_t key;
};

inline std::uint32_t keys[] = {
	SDLK_W,
	SDLK_S,
	SDLK_A,
	SDLK_D,
};

inline std::unordered_map<std::uint32_t, Keybind> keybinds;

inline void setupKeybinds()
{
	for (int i = 0; i < std::size(keys); i++)
	{
		Keybind key{ .key = keys[i] };
		keybinds[keys[i]] = key;
	}
}
