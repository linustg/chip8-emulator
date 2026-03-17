#include "chip8.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <vector>

static constexpr uint8_t FONT[] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80, // F
};

void Chip8::setKey(uint8_t key, bool pressed) { keypad[key] = pressed; }

Chip8::Chip8(const std::string &filepath, IDisplay &display)
    : display_(display) {
  memset(memory, 0, sizeof(memory));
  memset(V, 0, sizeof(V));
  memset(stack, 0, sizeof(stack));
  memset(keypad, 0, sizeof(keypad));
  I = 0; SP = 0; delayTimer = 0; soundTimer = 0;
  memcpy(memory, FONT, sizeof(FONT));
  loadROM(filepath);
  PC = LOAD_ADDRESS;
}

void Chip8::loadROM(const std::string &filepath) {
  std::ifstream file(filepath, std::ios::binary | std::ios::ate);
  std::streamsize size{file.tellg()};
  file.seekg(0, std::ios::beg);

  std::vector<char> buffer(size);
  file.read(buffer.data(), size);

  for (int i = 0; i < size; i++) {
    memory[0x200 + i] = buffer[i];
  }
}

void Chip8::cycle() {
  // fetch
  uint16_t opcode{static_cast<uint16_t>((memory[PC] << 8 | memory[PC + 1]))};
  PC += 2;

  // decode
  uint8_t type = (opcode & 0xF000) >> 12;
  uint8_t X = (opcode & 0x0F00) >> 8;
  uint8_t Y = (opcode & 0x00F0) >> 4;
  uint8_t N = opcode & 0x000F;
  uint8_t NN = opcode & 0x00FF;
  uint16_t NNN = opcode & 0x0FFF;

  // execute
  switch (type) {
  case 0x0:
    if (opcode == 0x00E0) {
      // CLS - clear the display
      display_.clear();
    } else if (opcode == 0x00EE) {
      // RET - return from subroutine
      PC = stack[--SP];
    }
    break;

  case 0x1:
    // JP - jump to location NNN
    PC = NNN;
    break;
  case 0x2:
    // CALL - call subroutine at NNN
    stack[SP++] = PC;
    PC = NNN;
    break;
  case 0x3:
    // SE VX, NN - skip next instruction if VX == NN
    if (V[X] == NN) {
      PC += 2;
    }
    break;
  case 0x4:
    // SNE VX, NN - skip next instruction if VX != NN
    if (V[X] != NN) {
      PC += 2;
    }
    break;
  case 0x5:
    // SE VX, VY - skip next instruction if VX == VY
    if (V[X] == V[Y]) {
      PC += 2;
    }
    break;
  case 0x6:
    // LD VX, NN - set VX == NN
    V[X] = NN;
    break;
  case 0x7:
    // ADD VX, NN - set VX = VX + NN
    V[X] += NN;
    break;
  case 0x8:
    // Arithmetic
    switch (N) {
    case 0x0:
      V[X] = V[Y];
      break; // LD
    case 0x1:
      V[X] |= V[Y];
      break; // OR
    case 0x2:
      V[X] &= V[Y];
      break; // AND
    case 0x3:
      V[X] ^= V[Y];
      break;  // XOR
    case 0x4: // ADD with carry
      V[0xF] = (V[X] + V[Y] > 0xFF) ? 1 : 0;
      V[X] += V[Y];
      break;
    case 0x5: // SUB
      V[0xF] = (V[X] > V[Y]) ? 1 : 0;
      V[X] -= V[Y];
      break;
    case 0x6: // SHR
      V[0xF] = V[X] & 0x1;
      V[X] >>= 1;
      break;
    case 0x7: // SUBN
      V[0xF] = (V[Y] > V[X]) ? 1 : 0;
      V[X] = V[Y] - V[X];
      break;
    case 0xE: // SHL
      V[0xF] = (V[X] >> 7) & 0x1;
      V[X] <<= 1;
      break;
    }
    break;
  case 0x9:
    // SNE VX , VY - skip if VX != VY
    if (V[X] != V[Y]) {
      PC += 2;
    }
    break;
  case 0xA:
    // LD - I, NNN - set I = NNN
    I = NNN;
    break;
  case 0xB:
    // JP V0, NNN - jump to NNN + V0
    PC = NNN + V[0];
    break;
  case 0xC:
    // RND VX, NN - VX = random byte & NN
    V[X] = (rand() % 256) & NN;
    break;
  case 0xD:
    // DRW VX, VY, N - draw sprite
    draw(X, Y, N);
    break;
  case 0xE:
    if (NN == 0x9E) {
      // SKP VX - skip if key VX is pressed
      if (keypad[V[X]]) {
        PC += 2;
      }
    } else if (NN == 0xA1) {
      // SKP VX - skip if key VX is not pressed
      if (!keypad[V[X]]) {
        PC += 2;
      }
    }
    break;
  case 0xF:
    switch (NN) {
    case 0x07: // LD VX, DT
      V[X] = delayTimer;
      break;
    case 0x15: // LD DT, VX
      delayTimer = V[X];
      break;
    case 0x18: // LD ST, VX
      soundTimer = V[X];
      break;
    case 0x1E: // ADD I, VX
      I += V[X];
      break;
    case 0x0A: /*. wait for key */
      waitForKey(X);
      break;
    case 0x29: // LD F, VX (font)
      I = V[X] * 5;
      break;
    case 0x33: // BCD
      memory[I] = V[X] / 100;
      memory[I + 1] = (V[X] / 10) % 10;
      memory[I + 2] = V[X] % 10;
      break;
    case 0x55: // LD [I], VX
      for (int i = 0; i <= X; i++) {
        memory[I + i] = V[i];
      }
      break;
    case 0x65: // LD VX, [I]
      for (int i = 0; i <= X; i++) {
        V[i] = memory[I + i];
      }
      break;
    }
    break;

  default: // Unknown opcode
    printf("Unknown opcode: 0x%04X\n", opcode);
    break;
  }

  if (delayTimer > 0) --delayTimer;
  if (soundTimer > 0) --soundTimer;
}

void Chip8::draw(uint8_t x, uint8_t y, uint8_t n) {
  uint8_t xPos{static_cast<uint8_t>(V[x] % 64)};
  uint8_t yPos{static_cast<uint8_t>(V[y] % 32)};
  V[0xF] = 0;

  for (int row = 0; row < n; row++) {
    uint8_t spriteByte = memory[I + row];

    for (int col = 0; col < 8; col++) {
      // Check each bit of the sprite byte, left to right
      if (spriteByte & (0x80 >> col)) {
        int px = (xPos + col) % 64;
        int py = (yPos + row) % 32;

        if (display_.setPixel(px, py)) {
          // collision
          V[0xF] = 1;
        }
      }
    }
  }
}

void Chip8::waitForKey(const uint8_t &x) {
  bool keyPressed{false};
  for (int i = 0; i < 16; i++) {
    if (keypad[i]) {
      V[x] = i;
      keyPressed = true;
      break;
    }
  }
  if (!keyPressed) {
    // re-run this instruction in the next cycle
    PC -= 2;
  }
}