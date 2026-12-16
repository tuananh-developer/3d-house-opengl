# AURELIA — Private Estate

A standalone C++ / OpenGL architectural scene that builds a luxury Mediterranean-inspired villa from procedural geometry. The house is rendered by the application itself; no generated house image, background plate, or pre-rendered scene is used.

## Architecture and scene

- Two-storey limestone residence with a tall central arched glazed entry, timber double doors, pilasters, stone arch voussoirs and layered front steps.
- Dark charcoal pitched roof with ridge/eave trim and individual slate-tile courses.
- Floor-to-ceiling ground-floor glazing, divided upper windows, balcony balustrade and warm interior accents.
- Separate garage wing with a low-poly executive car, glass and metallic details, and warm ceiling strips.
- Front reflecting pool with coping, surface colour, waterfall feature wall and underwater accent lights.
- Stone driveway, patterned paving, clipped shrubs, palms, canopy trees, flower beds, façade uplights and illuminated bollards.
- Orbit camera, scroll zoom, day/night toggle and wireframe inspection.

## Fedora build

```bash
sudo dnf install gcc-c++ cmake freeglut-devel mesa-libGL-devel mesa-libGLU-devel
cmake -S villa_showcase -B build-villa -DCMAKE_BUILD_TYPE=Release
cmake --build build-villa --parallel
./build-villa/luxury-villa
```

## Controls

| Input | Action |
|---|---|
| Left mouse drag | Orbit around the estate |
| Mouse wheel | Zoom in / out |
| `D` | Toggle day / night |
| `V` | Toggle wireframe |
| `R` | Reset camera |
| `Esc` or `Q` | Quit |

## Rendering notes

The project uses the compatibility-profile OpenGL pipeline and procedural meshes / primitives so it can run with FreeGLUT and Mesa. It is an interactive low-poly architectural visualization, not a physically based photorealistic renderer. Validate composition and lighting in a desktop OpenGL session.
