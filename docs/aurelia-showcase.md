# AURELIA — Grand 4-Tier Ultra-Luxury Private Compound

A standalone C++ / OpenGL architectural visualization of a ~64m-wide 4-tier estate spanning a `76m × 60m` landscaped compound. The mansion, visible multi-floor interiors, penthouse sky terrace, belvedere observatory crown, private helipad and VIP lounge, 3-car supercar gallery, east tennis clubhouse, west wellness spa pavilion, infinity-pool resort, koi courtyard, marble gazebo, championship tennis court, and procedural textures are generated entirely in C++ / OpenGL with no external image or model assets.

## Source and build layout

AURELIA's implementation lives in `src/villa_showcase/`, beneath the repository's single top-level `src/` directory. Its `luxury-villa` executable is declared in the root `CMakeLists.txt`, alongside the team's `3d-house-opengl` target. Dependencies and compiler settings are shared; the two applications remain separate executables.

Build and run from the repository root:

```bash
cmake -S . -B build-villa -DCMAKE_BUILD_TYPE=Release
cmake --build build-villa --target luxury-villa --parallel
./build-villa/luxury-villa
```

## Visual and architectural highlights

- **Monumental compound-scale architecture (~64m wingspan):**
  - **Main residence and 4th-tier belvedere crown:** Three-storey limestone palace with a widened triple-height arched entry crowned by a classical triangular pediment and gold medallion, dentil cornice mouldings, champagne-brass pivot doors, four-column porte-cochere with timber-lined illuminated canopy, imperial split staircase with gold balustrades, 5-tier crystal chandelier, formal salon with live fireplace and baby grand piano, banquet dining room, show kitchen with hanging pot rack and wine cellar, master suite with vanity and canopy bed, and billiard lounge. Above are a Level 3 glass penthouse and a 4th-tier glazed Belvedere Sky-Observatory with telescope and pyramid crown reaching 14.3m.
  - **West residential and wellness spa pavilions:** Two-storey guest wing with conservatory lounge, guest suite, pool-facing balcony and pergola roof terrace, extended by a far-west glass Wellness Spa Pavilion featuring an indoor heated plunge pool, tiered cedar sauna, massage beds and rooftop fire-table sunset garden deck.
  - **East 3-car supercar pavilion, helipad and tennis clubhouse:** 17m-wide showroom housing three sculpted supercars on brass-ringed turntables, crowned by an illuminated octagonal helipad, a twin-turbine helicopter with rotating blades, glass rooftop Helipad VIP Observation Lounge, and an adjoining glass-and-slate Tennis Viewing Clubhouse overlooking the tournament court.
- **Olympic two-tier infinity pool, dual cabanas and fire bowls:** Animated 3D rippling water surface spilling over a wet-edge infinity wall into a catch basin, three flickering stone fire bowls, elevated jacuzzi spa, cascading slate waterfall, teak resort promenade with draped cabanas, loungers and cantilever parasols.
- **Grand arrival boulevard, tennis court and marble gazebo:** Twin guardhouse gate pavilions, palm-lined boulevard leading to a monumental 3-tier fountain, ceremonial marble bridge over reflecting ponds, classical octagonal marble garden gazebo, and a rear-east tournament tennis court with stadium floodlights.
- **Japanese koi courtyard:** Inset slate koi pond with champagne waterline detailing, animated caustic water, hand-built animated koi, floating lily pads, lotus blooms, stepping stones and illuminated Japanese stone lantern.
- **Three atmospheric modes (`D`) and planar ground shadows:** Daylight, Golden Hour Sunset, and Starlit Evening with twinkling stars, moon corona, atmospheric distance fog and stencil-buffered real-time ground shadows.
- **Silky damped camera (`1`–`9`, `C`):** Nine curated viewpoints covering the grand compound, infinity resort, porte-cochere, 3-car helipad wing, aerial overview, rear tennis court and gazebo, living salon, koi courtyard, and west spa wings, plus a hands-free cinematic drone tour.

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
