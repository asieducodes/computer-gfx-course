# Assignment 01: Procedural & Random Image Generation

## Overview
This assignment implements a foundational 3D vector math class (`Vector3D`) and a pixel buffer image class (`Image`) in C++, exporting procedurally generated images in binary PPM (`P6`) format without external libraries.

## Features
- **`Vector3D`**: Supports magnitude, normalization, dot product, cross product, and scalar/vector arithmetic operators.
- **`Image`**: Manages 2D pixel grids with bounds checking and binary `.ppm` file export.
- **Generators**:
  - `random_noise.ppm` — Uniform RGB pixel noise.
  - `random_gradient.ppm` — Vertical linear interpolation between two random colors.
  - `random_checkerboard.ppm` — Alternating grid pattern using randomized RGB pairs.
  - `random_circles.ppm` — Procedurally placed circles with random radii and colors.

## Build & Run
From the `src/` directory:
```bash
g++ -std=c++17 main.cpp -o main
./main
```
Generated images are saved to the `output/` folder.
