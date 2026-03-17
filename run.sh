#!/bin/sh
set -e
./build.sh
./build/chip8 "$@"
