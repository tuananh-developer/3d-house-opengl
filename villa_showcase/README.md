# AURELIA — Private Estate / Daylight Edition

A standalone C++ / OpenGL architectural visualization. The villa, garden and site are assembled from procedural OpenGL geometry; there is no generated house image, pre-rendered background plate, or photo texture standing in for the building.

## Design and visual scene

- Two-storey Mediterranean-inspired residence with pale limestone volumes, a tall arched glazed entry, timber double doors, stone voussoirs, pilasters and layered entrance steps.
- Dark charcoal pitched roof with ridge/eave trim and individually modelled slate-tile courses.
- Large divided floor-to-ceiling glazing, upper windows, balcony balustrade and warm interior accents.
- Independent garage wing with a low-poly executive car and warm architectural ceiling strips.
- Turquoise reflecting pool with coping, waterfall feature wall and underwater accent lights.
- Patterned stone driveway, green lawns, clipped shrubs, topiary, palms, canopy trees and ornamental flower beds in pink, red, violet, yellow and blue.
- Daylight-first presentation with a blue gradient sky, soft white clouds, sun disk, distant green hills and a brighter garden palette. Press `D` to switch to evening ambience.

## Fedora build

```bash
cmake -S villa_showcase -B build-villa -DCMAKE_BUILD_TYPE=Release
cmake --build build-villa --parallel
./build-villa/luxury-villa
```

## Controls

| Input | Action |
|---|---|
| Left mouse drag | Orbit around the estate |
| Mouse wheel | Zoom in / out |
| `D` | Toggle daylight / evening |
| `V` | Toggle wireframe |
| `R` | Reset camera |
| `Esc` or `Q` | Quit |

## Rendering notes

The project uses compatibility-profile OpenGL, FreeGLUT and procedural meshes / primitives. It targets an interactive architectural-design preview and is not a physically based photorealistic renderer. CI verifies compilation, while the final appearance should be inspected in a desktop OpenGL session.
