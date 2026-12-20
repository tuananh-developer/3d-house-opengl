# AURELIA architecture

## Overview

AURELIA is a single-window C++17 application using FreeGLUT and the OpenGL compatibility profile. The entry point and render orchestration live in `src/main.cpp`; scene geometry is separated into reusable primitives, environment, villa and texture modules.

## Module responsibilities

| Module | Responsibility |
|---|---|
| `main.cpp` | Window creation, FreeGLUT callbacks, camera state and presets, lighting modes, animation updates, projected shadows, HUD and render orchestration |
| `math_types.hpp` | Shared `V3` and `RenderContext` types, lighting-mode enum, interpolation and procedural 2D noise helpers |
| `primitives.cpp/.hpp` | Reusable OpenGL geometry and material helpers: boxes, quads, triangles, cylinders, rings, spheres, arches and light beams |
| `scene_env.cpp/.hpp` | Sky and backdrop, landscape, compound environment, opaque geometry, transparent effects and environment shadow casters |
| `scene_villa.cpp/.hpp` | Main residence, interior spaces, architectural wings and villa shadow/transparent passes |
| `textures.cpp/.hpp` | Procedural texture creation and texture initialization used by the scene |

All scene code is contained in the `aurelia` namespace where shared types and rendering helpers are exposed.

## Frame lifecycle

1. FreeGLUT dispatches input, resize, idle and display callbacks.
2. `updateIdle()` advances animation time and smoothly interpolates the camera toward its target. When the cinematic tour is enabled, it updates the tour camera path.
3. `display()` selects the clear color for the active lighting mode, draws the sky/backdrop, then establishes the camera view with `gluLookAt`.
4. The lighting setup configures the sun/moon key light, sky fill, warm architectural light and fire-pit accent, plus atmospheric fog.
5. The opaque environment and villa geometry are drawn.
6. A stencil-buffered planar shadow pass projects scene shadow casters onto the ground.
7. Transparent environment and villa effects are drawn, including water, glass, flames and glows.
8. The HUD is drawn in screen space and `glutSwapBuffers()` presents the completed frame.

## Camera and interaction

The camera is controlled by smoothed yaw, pitch, distance and target values. Mouse dragging orbits or pans; the mouse wheel changes zoom. Arrow keys pan the target, number keys select nine curated camera presets, and `C` toggles the cinematic drone tour. The `R` key restores the default camera state.

## Lighting and animation

The `RenderContext` stores the active lighting mode, elapsed animation time and flags shared by the scene renderers. Pressing `D` cycles daylight, golden-hour sunset and starlit evening. `Space` pauses or resumes time-dependent animation. The scene uses fixed-function lighting, procedural texture mapping, fog, blending and stencil-assisted planar shadows.

## Render pipeline

The renderer intentionally separates the scene into passes:

- **Opaque pass:** solid environment and villa geometry.
- **Shadow pass:** projected shadow casters with stencil protection against repeated darkening.
- **Transparent pass:** water, waterfall, architectural glass, flames and glow effects.
- **HUD pass:** screen-space controls and cinematic letterbox bars.

Keep transparent effects after opaque geometry and restore OpenGL state after temporary changes.

## Design boundaries

The project currently targets the OpenGL compatibility pipeline. A migration to shaders, VAOs and VBOs would be a separate architectural change requiring its own design and validation plan.


## Computer graphics learning modules

The repository now includes a dependency-free algorithm layer in src/cg_math.hpp,
src/cg_algorithms.hpp and src/cg_algorithms.cpp. It contains homogeneous 2D/3D
transforms, camera/projection matrices, viewport mapping, rasterization, line clipping,
color-space conversion, parametric meshes, Bézier evaluation, back-face classification,
Lambert/Phong illumination and a CPU reference depth buffer.

The runtime camera path uses the hand-built cg::Mat4::lookAt and
cg::Mat4::perspective matrices. The sphere, torus and tapered-cylinder primitives
also generate their geometry from parametric equations. OpenGL still performs GPU
rasterization, fixed-function material lighting, and the actual depth-buffer test;
the CPU algorithms are reference implementations and testable coursework examples.

Run the independent algorithm tests with:

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure
