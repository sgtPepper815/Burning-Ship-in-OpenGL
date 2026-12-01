# Burning Ship Fractal

An interactive Burning Ship fractal renderer written in C++17 using OpenGL and GLSL. The fractal is calculated directly on the GPU using a fragment shader, allowing real-time exploration.

## Features

- GPU-based fractal rendering
- Interactive zooming using the mouse wheel
- Navigation using WASD

## Screenshots

![Burning Ship Overview](images/overview.png)

![Burning Ship Zoom](images/zoom.png)

## Technologies

- C++17
- OpenGL
- GLSL
- GLFW
- GLAD
- CMake

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Controls

| Input | Action |
|---|---|
| Mouse Wheel | Zoom in / out |
| W / A / S / D | Move around |
