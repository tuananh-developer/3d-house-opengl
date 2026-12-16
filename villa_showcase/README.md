# AURELIA — Luxury Villa Visualization

A standalone OpenGL architectural scene. This is a new villa concept and does not reuse the existing team house or landscape implementation.

## Features
- Contemporary two-storey villa with offset volumes, cantilevered roof, timber entrance portal, floor-to-ceiling glazing and balcony.
- Independent landscaped site with infinity pool, terrace, stepping-stone approach, planting beds, trees, palms and boundary wall.
- Furnished interior silhouettes visible through the glass.
- Night/day ambience, warm garden bollards, orbit camera, zoom and wireframe inspection.
- Separate CMake project; does not alter the repository's root target.

## Fedora build
```bash
sudo dnf install gcc-c++ cmake freeglut-devel mesa-libGL-devel mesa-libGLU-devel
cmake -S villa_showcase -B build-villa -DCMAKE_BUILD_TYPE=Release
cmake --build build-villa --parallel
./build-villa/luxury-villa
```

## Controls
- Left mouse drag: orbit
- Mouse wheel: zoom
- D: day/night
- V: wireframe
- R: reset camera
- Esc: quit

This is a procedural OpenGL compatibility-profile model, not a photorealistic physically based renderer. Validate appearance on a desktop OpenGL session.
