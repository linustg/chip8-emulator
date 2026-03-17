#ifndef CHIP8_SRC_DISPLAY_HPP
#define CHIP8_SRC_DISPLAY_HPP

#include "idisplay.hpp"
#include <SDL2/SDL.h>
#include <array>
#include <memory>

/// Custom deleter for SDL_Window used with unique_ptr.
struct SDLWindowDeleter {
  void operator()(SDL_Window *w) { SDL_DestroyWindow(w); }
};

/// Custom deleter for SDL_Renderer used with unique_ptr.
struct SDLRendererDeleter {
  void operator()(SDL_Renderer *r) { SDL_DestroyRenderer(r); }
};

using SDLWindowPtr   = std::unique_ptr<SDL_Window,   SDLWindowDeleter>;
using SDLRendererPtr = std::unique_ptr<SDL_Renderer, SDLRendererDeleter>;

/// SDL-backed implementation of IDisplay.
///
/// Maintains a 64×32 boolean pixel buffer. Each call to render() flushes
/// the buffer to the SDL window, scaling each CHIP-8 pixel to a 10×10 rect.
/// Ghost-frame blending (OR with the previous frame) eliminates the flicker
/// caused by CHIP-8's XOR erase-and-redraw pattern.
class Display : public IDisplay {
public:
  static constexpr int WIDTH  = 64; ///< CHIP-8 display width in pixels.
  static constexpr int HEIGHT = 32; ///< CHIP-8 display height in pixels.

  /// Destroys SDL resources in the correct order (renderer before window).
  ~Display();

  /// Initialises SDL, creates the window and renderer.
  /// @return false if any SDL call fails.
  bool init();

  /// Turns off every pixel in the frame buffer (opcode 00E0 - CLS).
  void clear() override;

  /// XORs the pixel at (x, y), wrapping at screen edges.
  /// @return true if the pixel was erased (collision flag for VF).
  bool setPixel(int x, int y) override;

  /// Renders the frame buffer to the SDL window.
  /// Pixels on in either the current or previous frame are drawn,
  /// smoothing out single-frame erase/redraw flicker.
  void render() override;

private:
  SDLWindowPtr   window;
  SDLRendererPtr renderer;

  std::array<bool, WIDTH * HEIGHT> pixels{};     ///< Current frame buffer.
  std::array<bool, WIDTH * HEIGHT> prevPixels{}; ///< Previous frame buffer (ghost blending).
};

#endif // CHIP8_SRC_DISPLAY_HPP
