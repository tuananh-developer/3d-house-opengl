# AURELIA — Grand 4-Tier Ultra-Luxury Private Compound

A standalone C++ / OpenGL architectural visualization of a ~64m-wide 4-tier billionaire estate spanning a `76m × 60m` landscaped compound. The mansion, visible multi-floor interiors, penthouse sky terrace, belvedere observatory crown, private helipad & VIP lounge, 3-car supercar gallery, east tennis clubhouse, west wellness spa pavilion, olympic infinity pool resort, koi courtyard, marble gazebo, championship tennis court, and procedural textures are generated entirely in C++ / OpenGL with no external image or model assets.

## Source layout

All C++ source files in this repository are kept under the single top-level `src/` directory. AURELIA's implementation is in `src/villa_showcase/`; this folder contains only the standalone CMake configuration and this README.

## Visual & architectural highlights

- **Monumental Compound-Scale Architecture (~64m Wingspan)**:
  - **Main Residence & 4th-Tier Belvedere Crown**: Three-storey limestone palace with a widened triple-height arched entry crowned by a classical triangular pediment & gold medallion, dentil cornice mouldings, champagne-brass pivot doors, four-column porte-cochere with timber-lined illuminated canopy, imperial split staircase with gold balustrades, 5-tier crystal chandelier, formal salon with live fireplace & baby grand piano, banquet dining room, show kitchen with hanging pot rack & wine cellar, master suite with vanity & canopy bed, and billiard lounge — topped by a Level 3 glass penthouse and a 4th-tier glazed Belvedere Sky-Observatory with telescope & pyramid crown reaching 14.3m.
  - **West Residential & Wellness Spa Pavilions**: Two-storey guest wing (conservatory lounge, guest suite, pool-facing balcony, pergola roof terrace) seamlessly extended by a far-west glass Wellness Spa Pavilion featuring an indoor heated plunge pool, tiered cedar sauna, massage beds and rooftop fire-table sunset garden deck.
  - **East 3-Car Supercar Pavilion, Helipad & Tennis Clubhouse**: 17m-wide showroom housing three sculpted supercars (midnight sapphire GT, rosso exotic coupe & pearl champagne hypercar) on brass-ringed turntables, crowned by a large octagonal illuminated helipad (`H`), 1.24× twin-turbine helicopter with rotating blades, glass rooftop Helipad VIP Observation Lounge, and an adjoining glass-and-slate Tennis Viewing Clubhouse overlooking the tournament court.
- **Olympic Two-Tier Infinity Pool, Dual Cabanas & Fire Bowls**: `16.8m × 7.6m` animated 3D rippling water surface spilling over a wet-edge infinity wall into a catch basin, three flickering stone fire-bowls, elevated jacuzzi spa, 5.2m cascading slate waterfall, teak resort promenade with two 4-post draped cabanas, four loungers, and dual cantilever parasols.
- **Grand Arrival Boulevard, Tennis Court & Marble Gazebo**: Twin guardhouse gate pavilions, palm-lined boulevard leading to a monumental 3-tier fountain, ceremonial marble bridge over twin reflecting ponds, classical octagonal marble garden gazebo, and a rear-east tournament tennis court with four stadium floodlights.
- **Japanese Koi Courtyard**: Inset slate koi pond with champagne waterline detailing, animated caustic water, five hand-built animated koi, floating lily pads, lotus blooms, stepping stones and illuminated Japanese stone lantern.
- **Three Atmospheric Modes (`D`) + Planar Ground Shadows**: Daylight, Golden Hour Sunset, and Starlit Evening with twinkling stars, moon corona, atmospheric distance fog (`GL_FOG`), and stencil-buffered real-time ground shadows.
- **Silky Damped Camera (`1`–`9`, `C`)**: Nine curated viewpoints covering the grand compound, infinity resort, porte-cochere, 3-car helipad wing, aerial overview, rear tennis court & gazebo, living salon, koi courtyard, and west spa wings, plus a hands-free cinematic drone tour.

## Build & Run

Run these commands from the repository root:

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
| `1` – `9` | Camera presets (Hero, Poolside, Atrium, Helipad, Aerial, Rear Lounge, Interior Close-Up, Koi Courtyard, West Pavilion) |
| `C` | Toggle cinematic drone tour |
| `D` | Cycle lighting (Daylight → Golden Hour Sunset → Starlit Evening) |
| `Space` | Pause / resume animations |
| `T` | Toggle procedural textures |
| `H` | Toggle HUD overlay |
| `V` | Toggle wireframe |
| `R` | Reset camera |
| `Esc` or `Q` | Quit |
