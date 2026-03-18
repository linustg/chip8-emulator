#include <SDL2/SDL.h>

#include "audio.hpp"
#include "chip8.hpp"
#include "display.hpp"
#include "input.hpp"

/// Number of CPU cycles executed per rendered frame.
/// At 60 fps this yields ~480 cycles/second, approximating the original
/// CHIP-8 interpreter speed of ~500 Hz.
static constexpr int CYCLES_PER_FRAME = 8;

/// Entry point. Expects the ROM path as the first command-line argument.
int main(int argc, char *argv[]) {
  if (argc < 2) {
    SDL_Log("Usage: chip8 <rom>");
    return 1;
  }

  Display display;
  if (!display.init()) {
    return 1;
  }

  Audio audio;
  audio.init(); // non-fatal if audio device is unavailable

  Chip8 chip8(argv[1], display);

  bool running = true;
  SDL_Event event;

  while (running) {
    Uint32 frameStart = SDL_GetTicks();

    // Process all pending SDL events.
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      } else if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
        // Translate the SDL scancode to a CHIP-8 key index and forward it.
        auto it = keyMap().find(event.key.keysym.scancode);
        if (it != keyMap().end())
          chip8.setKey(it->second, event.type == SDL_KEYDOWN);
      }
    }

    // Run the CPU for one frame's worth of cycles.
    for (int i = 0; i < CYCLES_PER_FRAME; ++i)
      chip8.cycle();

    // Drive the beeper from the sound timer.
    audio.setPlaying(chip8.isSoundActive());

    // Flush the pixel buffer to the screen.
    display.render();

    // Cap to ~60 fps.
    Uint32 elapsed = SDL_GetTicks() - frameStart;
    if (elapsed < 16)
      SDL_Delay(16 - elapsed);
  }

  return 0;
}
