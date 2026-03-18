#ifndef CHIP8_SRC_CHIP8_HPP
#define CHIP8_SRC_CHIP8_HPP

#include "idisplay.hpp"
#include <cstdint>
#include <string>

/// Address in memory where ROM programs are loaded.
constexpr uint16_t LOAD_ADDRESS = 0x200;

/// CHIP-8 CPU emulator.
///
/// Implements the full CHIP-8 instruction set. The CPU draws to an IDisplay
/// and reads key state via setKey(). Call cycle() once per CPU tick to fetch,
/// decode, and execute one opcode.
class Chip8 {
public:
  /// Loads the ROM at @p filepath into memory and resets all CPU state.
  /// @param display  Rendering target; must outlive this object.
  explicit Chip8(const std::string &filepath, IDisplay &display);

  /// Fetches, decodes, and executes one opcode. Also decrements timers.
  void cycle();

  /// Updates the state of a key in the keypad.
  /// @param key      CHIP-8 key index (0x0–0xF).
  /// @param pressed  true on key-down, false on key-up.
  void setKey(uint8_t key, bool pressed);

  /// Returns true while the sound timer is non-zero (i.e. a beep should play).
  bool isSoundActive() const { return soundTimer > 0; }

private:
  uint8_t  memory[4096]; ///< 4 KB address space; font at 0x000, ROM at 0x200.
  uint8_t  V[16];        ///< General-purpose registers V0–VF.
  uint16_t I;            ///< Index register (used for memory addresses).
  uint16_t PC;           ///< Program counter.
  uint8_t  SP;           ///< Stack pointer.
  uint16_t stack[16];    ///< Call stack for subroutine return addresses.
  uint8_t  delayTimer;   ///< Decrements at 60 Hz; read/written by opcodes.
  uint8_t  soundTimer;   ///< Decrements at 60 Hz; beeps while non-zero.
  uint8_t  keypad[16];   ///< Key state for each of the 16 CHIP-8 keys.
  IDisplay &display_;    ///< Rendering target injected at construction.

  /// Reads the ROM file and copies it into memory starting at LOAD_ADDRESS.
  void loadROM(const std::string &filepath);

  /// Executes the DRW opcode: draws an N-byte sprite from memory[I] at (V[x], V[y]).
  /// XORs each sprite bit onto the pixel buffer; sets VF on collision.
  void draw(uint8_t x, uint8_t y, uint8_t n);

  /// Blocks (re-runs the current instruction) until any key is pressed,
  /// then stores the key index in V[x].
  void waitForKey(const uint8_t &x);
};

#endif // CHIP8_SRC_CHIP8_HPP
