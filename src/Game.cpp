#include "Game.h"

bool Game::init() {
    if (!SDL_Init(SDL_FLAGS)) {
        fprintf(stderr, "Error initializing SDL3: %s\n", SDL_GetError());
        return false;
    }

    this->window = SDL_CreateWindow(
            "2048",
            WIDTH,
            HEIGHT,
            SDL_WINDOW_VULKAN
    );

    if (!this->window) {
        fprintf(stderr, "Error initializing Window: %s\n", SDL_GetError());
    }

    this->renderer = SDL_CreateRenderer(this->window, "vulkan");

    if (!this->renderer) {
        fprintf(stderr, "Error initializing Renderer: %s\n", SDL_GetError());
    }

    return true;
}

void Game::run() {
    SDL_Event event;
    bool quit = false;
    while (!quit) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                quit = true;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.scancode == SDL_SCANCODE_ESCAPE) {
                    quit = true;
                }
            }
        }
        SDL_SetRenderDrawColor(this->renderer, 16, 16, 16, 255);
        SDL_RenderClear(this->renderer);
        SDL_RenderPresent(this->renderer);
    }
}

void Game::destroy() {
    if (this->window) {
        SDL_DestroyWindow(this->window);
        this->window = nullptr;
    }
    if (this->renderer) {
        SDL_DestroyRenderer(this->renderer);
        this->renderer = nullptr;
    }
    SDL_Quit();
}
