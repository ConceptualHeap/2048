#include "Game.h"

bool Game::init() {
  if (!SDL_Init(SDL_FLAGS)) {
    fprintf(stderr, "Error initializing SDL3: %s\n", SDL_GetError());
    return false;
  }

  this->window = SDL_CreateWindow("2048", WIDTH, HEIGHT, SDL_WINDOW_VULKAN);

  if (!this->window) {
    fprintf(stderr, "Error initializing Window: %s\n", SDL_GetError());
    return false;
  }

  this->renderer = SDL_CreateRenderer(this->window, "vulkan");

  if (!this->renderer) {
    fprintf(stderr, "Error initializing Renderer: %s\n", SDL_GetError());
    return false;
  }

  if (!this->load_assets())
    return false;

  return true;
}

bool Game::load_assets() {
  this->background_texture =
      IMG_LoadTexture(this->renderer, "../images/background.jpg");

  if (!this->background_texture) {
    fprintf(stderr, "Error loading texture: %s\n", SDL_GetError());
    return false;
  }

  this->player.texture =
      IMG_LoadTexture(this->renderer, "../images/player.jpg");

  if (!this->player.texture) {
    fprintf(stderr, "Error loading texture: %s\n", SDL_GetError());
    return false;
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
        if (event.key.scancode == SDL_SCANCODE_W)
            this->player.y_vel = -1.0 * PLAYER_SPEED;
        if (event.key.scancode == SDL_SCANCODE_S)
            this->player.y_vel = 1.0 * PLAYER_SPEED;
        if (event.key.scancode == SDL_SCANCODE_A)
            this->player.x_vel = -1.0 * PLAYER_SPEED;
        if (event.key.scancode == SDL_SCANCODE_D)
            this->player.x_vel = 1.0 * PLAYER_SPEED;
      }
      
      if (event.type == SDL_EVENT_KEY_UP) {
        if (event.key.scancode == SDL_SCANCODE_W)
            this->player.y_vel = 0.0;
        if (event.key.scancode == SDL_SCANCODE_S)
            this->player.y_vel = 0.0;
        if (event.key.scancode == SDL_SCANCODE_A)
            this->player.x_vel = 0.0;
        if (event.key.scancode == SDL_SCANCODE_D)
            this->player.x_vel = 0.0;
      }
    }

    player.rect.x += player.x_vel;
    player.rect.y += player.y_vel;

    if (this->player.rect.x < 0) 
        this->player.rect.x = 0;
    if (this->player.rect.x > WIDTH - PLAYER_WIDTH) 
        this->player.rect.x = WIDTH - PLAYER_WIDTH;

    if (this->player.rect.y < 0) 
        this->player.rect.y = 0;
    if (this->player.rect.y > HEIGHT - PLAYER_HEIGHT) 
        this->player.rect.y = HEIGHT - PLAYER_HEIGHT;
    
    SDL_RenderClear(this->renderer);

    SDL_RenderTexture(this->renderer, this->background_texture, NULL, NULL);
    SDL_RenderTexture(this->renderer, this->player.texture, NULL, &this->player.rect);

    SDL_SetRenderDrawColor(this->renderer, 16, 16, 16, 255);
    SDL_RenderPresent(this->renderer);
  }
}

void Game::destroy() {
  if (this->background_texture) {
    SDL_DestroyTexture(this->background_texture);
    this->background_texture = nullptr;
  }
  
  if (this->player.texture) {
    SDL_DestroyTexture(this->player.texture);
    this->player.texture = nullptr;
  }

  if (this->renderer) {
    SDL_DestroyRenderer(this->renderer);
    this->renderer = nullptr;
  }

  if (this->window) {
    SDL_DestroyWindow(this->window);
    this->window = nullptr;
  }

  SDL_Quit();
}
