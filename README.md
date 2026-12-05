# Pixelbound

A C++17 2D game built with SFML 2.6.

## Features

- Tile-based world made from grass, dirt, water, and stone.
- Deterministic world generation with a pond, trail, and scattered stone.
- Solid water, stone, and world borders.
- Axis-separated player collision, allowing wall sliding.
- Camera that follows the player and stays within world boundaries.
- WASD or arrow-key movement; Escape closes the game.

## Build

```sh
cmake -S . -B build
cmake --build build -j3
./build/Pixelbound
```

Requires CMake 3.20+, a C++17 compiler, and SFML 2.6 development packages.
