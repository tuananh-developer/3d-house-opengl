# AURELIA — 3-Storey Ultra-Luxury Private Estate

A standalone C++ / OpenGL architectural visualization of a 3-storey billionaire compound. The villa, visible interiors, penthouse sky terrace, private helipad & helicopter, 2-car supercar gallery, resort infinity pool, and procedural textures are generated entirely in C++ / OpenGL with no external image or model assets.

## Visual & architectural highlights

- **Estate-Scale Architectural Composition**:
  - **Main Residence**: Three-storey limestone mansion with a widened triple-height arched entry, champagne-brass pivot doors, a four-column porte-cochere with a timber-lined illuminated canopy, imperial split staircase, three-tier crystal chandelier, formal salon, piano lounge, banquet dining room, master suite and billiard lounge.
  - **West Residential Pavilion**: A genuinely additional two-storey guest wing with independent floor plates, a panoramic conservatory lounge, private guest suite, full-length pool-facing balcony and a timber pergola roof terrace.
  - **Level 3 Glass Penthouse**: Set-back panoramic sky pavilion with a 360° terrace, floating walnut-soffit roof, warm perimeter coves and central skylight crown.
  - **East Supercar Pavilion**: Separate two-car glass showroom and rooftop helipad with helicopter, balancing the residential wing on the opposite side.
- **Supercar Gallery & Private Rooftop Helipad**: Glass-framed showroom wing housing two sculpted supercars (midnight sapphire GT & rosso exotic coupe) on turntable pads, crowned by an octagonal illuminated helipad (`H`) with pulsing perimeter beacons and a twin-turbine helicopter with rotating blades.
- **Two-Tier Resort Infinity Pool & Cabana**: Animated 3D rippling water surface spilling over a wet-edge infinity wall into a catch basin, corner flickering stone fire-bowls, elevated jacuzzi spa, cascading slate waterfall, 4-post draped cabana daybed, and sun loungers.
- **Three Atmospheric Modes (`D`) + Planar Ground Shadows**: Daylight, Golden Hour Sunset, and Starlit Evening with twinkling stars, moon corona, atmospheric distance fog (`GL_FOG`), and stencil-buffered real-time ground shadows.
- **Silky Damped Camera (`1`–`7`, `C`)**: Seven curated viewpoints (Hero Estate, Pool & Cabana, Grand Atrium, Helipad & Supercars, Aerial Overview, Rear Fire-Pit Lounge, Interior Salon Close-Up) plus a hands-free cinematic drone tour.

## Build & Run

```bash
cmake -S villa_showcase -B build-villa -DCMAKE_BUILD_TYPE=Release
cmake --build build-villa --parallel
./build-villa/luxury-villa
```

## Controls

| Input | Action |
|---|---|
| Left mouse drag | Orbit around the estate |
| Right / Middle drag or Arrow keys | Pan camera target |
| Mouse wheel | Zoom in / out |
| `1` – `7` | Camera presets (Hero, Poolside, Atrium, Helipad, Aerial, Rear Lounge, Interior Close-Up) |
| `C` | Toggle cinematic drone tour |
| `D` | Cycle lighting (Daylight → Golden Hour Sunset → Starlit Evening) |
| `Space` | Pause / resume animations |
| `T` | Toggle procedural textures |
| `H` | Toggle HUD overlay |
| `V` | Toggle wireframe |
| `R` | Reset camera |
| `Esc` or `Q` | Quit |
