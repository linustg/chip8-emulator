#ifndef CHIP8_SRC_IDISPLAY_HPP
#define CHIP8_SRC_IDISPLAY_HPP

/// Abstract interface for the CHIP-8 display.
///
/// Chip8 depends on this interface rather than a concrete SDL implementation,
/// which keeps the CPU core decoupled from the rendering backend.
class IDisplay {
public:
  virtual ~IDisplay() = default;

  /// Turns off every pixel in the frame buffer (opcode 00E0 - CLS).
  virtual void clear() = 0;

  /// XORs the pixel at (x, y) and returns true if the pixel was erased.
  /// A return value of true indicates a sprite collision (sets VF = 1).
  virtual bool setPixel(int x, int y) = 0;

  /// Flushes the current frame buffer to the screen.
  virtual void render() = 0;
};

#endif // CHIP8_SRC_IDISPLAY_HPP
