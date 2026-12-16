# AURELIA — 3-Storey Ultra-Luxury Private Estate

A standalone C++ / OpenGL architectural visualization of a 3-storey billionaire compound. The villa, visible interiors, penthouse sky terrace, private helipad & helicopter, 2-car supercar gallery, resort infinity pool, and procedural textures are generated entirely in C++ / OpenGL with no external image or model assets.

## Visual & architectural highlights

- **3-Storey Architectural Massing + Glass Penthouse**:
  - **Level 1 (Grand Arrival)**: Triple-height limestone arched entry portal with champagne-brass pivot doors, LED-underlit marble ceremonial steps, twin reflecting ponds & marble bridge, imperial split staircase, 3-tier crystal chandelier, velvet salon with baby grand piano, and formal banquet dining room.
  - **Level 2 (Private Suites & Cantilevered Balconies)**: Symmetrical front cantilevered terraces with glass-and-gold balustrades, master suite, and billiard lounge.
  - **Level 3 (Penthouse Sky Pavilion)**: Set-back panoramic glass penthouse wrapped in a 360° sky terrace, topped by a floating walnut-soffit modernist overhang roof with glowing LED perimeter coves and a central skylight crown.
- **Supercar Gallery & Private Rooftop Helipad**: Glass-framed showroom wing housing two sculpted supercars (midnight sapphire GT & rosso exotic coupe) on turntable pads, crowned by an octagonal illuminated helipad (`H`) with pulsing perimeter beacons and a twin-turbine helicopter with rotating blades.
- **Two-Tier Resort Infinity Pool & Cabana**: Animated 3D rippling water surface spilling over a wet-edge infinity wall into a catch basin, corner flickering stone fire-bowls, elevated jacuzzi spa, cascading slate waterfall, 4-post draped cabana daybed, and sun loungers.
- **Three Atmospheric Modes (`D`) + Planar Ground Shadows**: Daylight, Golden Hour Sunset, and Starlit Evening with twinkling stars, moon corona, atmospheric distance fog (`GL_FOG`), and stencil-buffered real-time ground shadows.
- **Silky Damped Camera (`1`–`7`, `C`)**: Seven curated viewpoints plus a 34-second director-led camera sequence. The cinematic tour eases between eight compositions (estate hero, arrival court, infinity pool, grand atrium, motor gallery, aerial masterplan, rear loggia, and a blue-hour finale), stages daylight / golden-hour / evening lighting, pauses briefly on each composition, and displays a shot title and progress slate. Press `C` again or move the camera to take manual control.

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
