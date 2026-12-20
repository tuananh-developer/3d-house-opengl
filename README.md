# AURELIA — Luxury Villa OpenGL Showcase

A C++17 / OpenGL architectural visualization of a grand private estate. The scene includes a multi-tier limestone residence with detailed interiors, a landscaped compound, infinity pool, koi courtyard, supercar pavilion, helipad, wellness spa, gazebo and tennis court.

The project is implemented procedurally in C++ and OpenGL; it does not require external 3D models or image assets.

## Build and run

### Fedora

```bash
sudo dnf install gcc-c++ cmake freeglut-devel mesa-libGL-devel mesa-libGLU-devel
```

### Ubuntu / Debian

```bash
sudo apt update
sudo apt install build-essential cmake freeglut3-dev libglu1-mesa-dev libgl1-mesa-dev
```

From the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target luxury-villa --parallel
./build/luxury-villa
```

To rebuild after source changes:

```bash
cmake --build build --target luxury-villa --parallel
```

To start with a clean build:

```bash
rm -rf build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target luxury-villa --parallel
```

## Features

- Four-tier luxury estate with visible multi-floor interiors.
- Penthouse terrace and belvedere sky-observatory.
- Three-car supercar gallery, rooftop helipad and VIP lounge.
- Infinity pool resort, waterfall, cabanas and fire bowls.
- Japanese koi courtyard with animated water and fish.
- Tennis clubhouse and championship court.
- Three lighting and atmosphere modes: daylight, sunset and starlit evening.
- Nine camera presets and a cinematic drone tour.
- Procedural textures, animated elements and projected ground shadows.
- Hand-built 4×4 view/projection matrices for the synthetic camera (no gluLookAt/gluPerspective in the camera path).
- Parametric sphere, torus and tapered-cylinder geometry generated from equations and triangle meshes.
- A standalone CG algorithms module: 2D homogeneous transforms, Bresenham/midpoint rasterization, Cohen-Sutherland clipping, RGB/CMY/HSV/HSL/CIE XYZ conversion, Bézier curves/patches, ruled/revolution surfaces, back-face tests, Lambert/Phong models and a CPU depth-buffer reference.
- Automated tests for the mathematics and algorithms above.

## Controls

| Input | Action |
|---|---|
| Left mouse drag | Orbit around the estate |
| Right / Middle drag or Arrow keys | Pan camera target |
| Mouse wheel | Zoom in / out |
| `1` – `9` | Camera presets |
| `C` | Toggle cinematic drone tour |
| `D` | Cycle daylight, sunset and evening |
| `Space` | Pause / resume animations |
| `T` | Toggle procedural textures |
| `H` | Toggle HUD |
| `V` | Toggle wireframe |
| `R` | Reset camera |
| `Esc` or `Q` | Quit |

## Repository layout

```text
.
├── .github/
│   └── workflows/
├── docs/
│   ├── architecture.md
│   ├── aurelia-showcase.md
│   ├── cg-concepts.md
│   ├── branch-protection.md
│   └── development.md
├── src/
│   ├── cg_algorithms.cpp
│   ├── cg_algorithms.hpp
│   ├── cg_math.hpp
│   ├── main.cpp
│   ├── math_types.hpp
│   ├── primitives.cpp
│   ├── primitives.hpp
│   ├── scene_env.cpp
│   ├── scene_env.hpp
│   ├── scene_villa.cpp
│   ├── scene_villa.hpp
│   ├── textures.cpp
│   └── textures.hpp
├── tests/
│   └── graphics_algorithms_tests.cpp
├── CMakeLists.txt
├── CONTRIBUTING.md
└── README.md
```

## Technical stack

- C++17
- OpenGL compatibility profile
- FreeGLUT and GLU
- CMake 3.16+
- GitHub Actions for Linux build and graphics-algorithm test verification

See [docs/cg-concepts.md](docs/cg-concepts.md) for the VKU Computer Graphics topic-to-source map. See [docs/architecture.md](docs/architecture.md) for module responsibilities and render flow, [docs/development.md](docs/development.md) for setup and troubleshooting, and [docs/aurelia-showcase.md](docs/aurelia-showcase.md) for the architectural feature overview.

## Contribution policy

All changes are submitted through pull requests targeting `main`. See [CONTRIBUTING.md](CONTRIBUTING.md).
