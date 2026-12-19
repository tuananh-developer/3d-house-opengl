# Development setup

## Requirements

- A C++17 compiler (GCC or Clang).
- CMake 3.16 or newer.
- OpenGL development libraries.
- FreeGLUT and GLU development libraries.
- A desktop display with an OpenGL-capable driver for interactive runtime testing.

## Fedora

```bash
sudo dnf install gcc-c++ cmake freeglut-devel mesa-libGL-devel mesa-libGLU-devel
```

## Ubuntu / Debian

```bash
sudo apt update
sudo apt install build-essential cmake freeglut3-dev libglu1-mesa-dev libgl1-mesa-dev
```

## Configure and build

Run from the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target luxury-villa --parallel
./build/luxury-villa
```

Rebuild after source changes:

```bash
cmake --build build --target luxury-villa --parallel
```

Start from a clean build directory:

```bash
rm -rf build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target luxury-villa --parallel
```

## Runtime verification

The CI workflow checks that CMake configures and compiles the application. It does not launch a graphical window, so perform visual checks in a desktop session.

Verify the following after changing rendering or input code:

1. Left-drag orbit, right/middle-drag pan, arrow-key pan and mouse-wheel zoom remain responsive.
2. Camera presets `1`–`9` frame their intended estate locations.
3. The cinematic tour (`C`) moves smoothly and can be exited using a preset or manual camera input.
4. Daylight, sunset and evening modes (`D`) update the sky, lighting and atmosphere.
5. Animation pause/resume (`Space`), procedural textures (`T`), HUD (`H`) and wireframe (`V`) behave as expected.
6. Water, glass, fire and glow effects render in the transparent pass without obscuring opaque geometry.
7. Projected ground shadows remain aligned with the scene and do not visibly flicker.
8. Resizing the window preserves a usable view and HUD layout.

The CI runner is headless and does not replace these visual checks.

## Troubleshooting

### CMake cannot find OpenGL or GLUT

Install the development packages, not only the runtime libraries. Re-run CMake after installing them.

### The executable cannot open a display

Launch it from a graphical desktop session. A headless CI runner can compile the program but cannot provide the normal interactive window.

### Transparent objects render incorrectly

Check the order of opaque and transparent scene passes, blending state, depth testing and depth writes. Restore any OpenGL state changed temporarily by a rendering helper.

### A surface looks unexpectedly dark

Check face-normal direction, material values, active lighting mode and light position. Custom geometry should submit a correct normal for each face.

## Code conventions

- Use C++17.
- Keep scene-specific code in the corresponding module under `src/`.
- Place reusable geometry helpers in `primitives.cpp/.hpp`.
- Keep shared render state in `RenderContext` and namespace `aurelia`.
- Isolate matrix and OpenGL state changes with balanced push/pop operations.
- Do not commit build output, generated binaries or IDE-specific files.
