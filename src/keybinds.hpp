#pragma once
#include <SDL3/SDL.h>
#include <unordered_map>
#include "SDL3/SDL_events.h"

struct Keybind
{
    bool pressed = false;
    unsigned int key;
};

inline unsigned int keys[] = {
    SDLK_W,
    SDLK_S,
    SDLK_A,
    SDLK_D,
};

inline std::unordered_map<unsigned int, Keybind> keybinds;

inline void setupKeybinds()
{
    for (int i = 0; i < std::size(keys); i++)
    {
        Keybind key{.key = keys[i]};
        keybinds[keys[i]] = key;
    }
}
