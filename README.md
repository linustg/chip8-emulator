# CHIP-8 Emulator

A CHIP-8 emulator written in C++17 with SDL2 for rendering and input.

## Features

- Full CHIP-8 instruction set
- 64×32 pixel display scaled to 640×320
- Ghost-frame blending to eliminate XOR-draw flicker
- 60 fps render loop
- 16-key hex keypad mapped to a standard keyboard

## Dependencies

- CMake 3.20+
- SDL2

## Building

```sh
./build.sh
```

This configures and builds with CMake and symlinks `compile_commands.json` to the project root for tooling.

## Running

```sh
./run.sh path/to/rom.ch8
```

Or after building manually:

```sh
./build/chip8 path/to/rom.ch8
```

## Controls

The CHIP-8 hex keypad is mapped to the left side of the keyboard:

```
CHIP-8   Keyboard
-------  --------
1 2 3 C  1 2 3 4
4 5 6 D  Q W E R
7 8 9 E  A S D F
A 0 B F  Z X C V
```

## ROMs

This repo includes a selection of ROMs from [kripod/chip8-roms](https://github.com/kripod/chip8-roms).


## Project Structure

```
src/
  main.cpp       — Entry point and game loop
  chip8.hpp/cpp  — CHIP-8 CPU emulator
  display.hpp/cpp— SDL rendering backend
  idisplay.hpp   — Display interface (decouples CPU from renderer)
  input.hpp      — SDL scancode → CHIP-8 key mapping
```
