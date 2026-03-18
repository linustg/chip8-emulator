#include "display.hpp"

#include <SDL2/SDL.h>

bool Display::init() {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return false;
  }
  window.reset(SDL_CreateWindow("CHIP-8", SDL_WINDOWPOS_CENTERED,
                                SDL_WINDOWPOS_CENTERED, 640, 320,
                                SDL_WINDOW_SHOWN));
  renderer.reset(
      SDL_CreateRenderer(window.get(), -1, SDL_RENDERER_ACCELERATED));

  return (window && renderer);
}

void Display::clear() { pixels.fill(false); }

// XORs the pixel at (x, y). Returns true if a pixel was erased (collision).
bool Display::setPixel(int x, int y) {
  int idx = (y % HEIGHT) * WIDTH + (x % WIDTH);
  pixels[idx] ^= true;
  return !pixels[idx];
}

void Display::render() {
  constexpr int SCALE = 10;
  SDL_SetRenderDrawColor(renderer.get(), 0, 0, 0, 255);
  SDL_RenderClear(renderer.get());
  SDL_SetRenderDrawColor(renderer.get(), 255, 255, 255, 255);
  for (int y = 0; y < HEIGHT; ++y) {
    for (int x = 0; x < WIDTH; ++x) {
      int idx = y * WIDTH + x;
      if (pixels[idx] || prevPixels[idx]) {
        SDL_Rect rect{x * SCALE, y * SCALE, SCALE, SCALE};
        SDL_RenderFillRect(renderer.get(), &rect);
      }
    }
  }
  SDL_RenderPresent(renderer.get());
  prevPixels = pixels;
}

Display::~Display() {
  renderer.reset();
  window.reset();
  SDL_Quit();
}