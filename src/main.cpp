#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <iostream>

struct {
    int w = 800;
    int h = 600;
} windowContext;
const char title[] = "Hello, world!";
SDL_Window* window;
SDL_Renderer* renderer;
bool isRunning;

void pollEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            isRunning = false;
        }
    }
}

int main(int argc, char* argv[])
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "Error: SDL could not be initalized!" << std::endl
                  << SDL_GetError() << std::endl;
        return -1;
    }

    window = SDL_CreateWindow(title, windowContext.w, windowContext.h, 0);
    if (!window)
    {
        std::cerr << "Error: Window could not be created!" << std::endl
                  << SDL_GetError() << std::endl;
        return -1;  
    }

    renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer)
    {
        std::cerr << "Error: Renderer could not be created!" << std::endl
                  << SDL_GetError() << std::endl;
        return -1;
    }
    isRunning = true;
    while (isRunning)
    {
        pollEvents();

        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}