#pragma once

#include "SDL3/SDL_render.h"

struct WindowContext
{
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    int width = 800;
    int height = 600;
    bool isRunning;
};

class Context
{
   public:
    static Context& get()
    {
        static Context instance;
        return instance;
    }

    Context(const Context&) = delete;
    void operator=(const Context&) = delete;

    WindowContext& getWindowContext() { return m_context; }
   private:
    Context() = default;
    WindowContext m_context;
};