#ifndef CHIP8_SRC_INPUT_HPP
#define CHIP8_SRC_INPUT_HPP

#include <SDL2/SDL.h>
#include <cstdint>
#include <unordered_map>

/// Returns a mapping from SDL scancodes to CHIP-8 key indices (0x0–0xF).
///
/// The CHIP-8 has a 16-key hex keypad arranged as:
///   1 2 3 C        mapped to keyboard:   1 2 3 4
///   4 5 6 D                              Q W E R
///   7 8 9 E                              A S D F
///   A 0 B F                              Z X C V
inline const std::unordered_map<SDL_Scancode, uint8_t> &keyMap() {
  static const std::unordered_map<SDL_Scancode, uint8_t> map = {
      {SDL_SCANCODE_1, 0x1}, {SDL_SCANCODE_2, 0x2}, {SDL_SCANCODE_3, 0x3},
      {SDL_SCANCODE_4, 0xC}, {SDL_SCANCODE_Q, 0x4}, {SDL_SCANCODE_W, 0x5},
      {SDL_SCANCODE_E, 0x6}, {SDL_SCANCODE_R, 0xD}, {SDL_SCANCODE_A, 0x7},
      {SDL_SCANCODE_S, 0x8}, {SDL_SCANCODE_D, 0x9}, {SDL_SCANCODE_F, 0xE},
      {SDL_SCANCODE_Z, 0xA}, {SDL_SCANCODE_X, 0x0}, {SDL_SCANCODE_C, 0xB},
      {SDL_SCANCODE_V, 0xF},
  };
  return map;
}

#endif // CHIP8_SRC_INPUT_HPP
