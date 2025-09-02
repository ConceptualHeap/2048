#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_video.h>
#include <iostream>

#define SDL_FLAGS SDL_INIT_VIDEO

#define WIDTH 1280
#define HEIGHT 720

class Game {
public:
    bool init();
    void run();
    void destroy();

private:
    SDL_Window* window;
    SDL_Renderer* renderer;
};
