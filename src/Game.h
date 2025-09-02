#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_video.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>

#define SDL_FLAGS SDL_INIT_VIDEO

#define WIDTH 1280
#define HEIGHT 720

#define PLAYER_WIDTH 128
#define PLAYER_HEIGHT 128
#define PLAYER_SPEED 1

class Player {
public:
    SDL_Texture* texture;
    SDL_FRect rect{ WIDTH / 2.0, HEIGHT / 2.0, PLAYER_WIDTH, PLAYER_HEIGHT };
    float x_vel = 0.0;
    float y_vel = 0.0;
};

class Game {
public:
    bool init();
    void run();
    void destroy();

private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* background_texture;
    Player player;

    bool load_assets();
};
