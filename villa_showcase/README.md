# STARK RESIDENCE — Malibu Point Cliffside Showcase

A standalone C++ / OpenGL architectural visualization inspired by the fictional coastal residence seen in the Iron Man films. This is an original procedural 3D interpretation of its visual language: sculptural cast-concrete forms, a glass living pavilion cantilevered above a Pacific-facing bluff, a cliff-edge infinity pool, a private flight deck, and a high-tech engineering garage.

The film residence is a digital concept rather than a real, fully built house. This project recreates recognizable architectural cues in procedural geometry; it is not a frame-for-frame copy or a pre-rendered image.

## Architectural highlights

- **Cantilevered coastal architecture:** broad elliptical concrete slabs, floating roof planes, angled structural supports, panoramic curved glazing, warm timber soffits, and a central roof skylight.
- **Pacific bluff environment:** stratified sandstone cliff face, broken rock ledges, animated ocean surface, specular sea glints, shoreline foam, and sparse California coastal planting.
- **Stark engineering workshop:** glass-fronted lower garage, prototype coupe, engineering tool wall, articulated robotic arm, illuminated armor display, and a glowing arc-reactor-inspired centerpiece.
- **Infinity pool and flight deck:** ocean-facing pool terrace, animated turquoise water, flush edge lighting, rooftop helipad, animated twin-rotor VTOL display, and perimeter beacons.
- **Atmospheric modes:** daylight, golden-hour sunset, and starlit evening with architectural lighting and atmospheric fog.
- **Cinematic tour:** eight directed compositions from the Pacific approach through the workshop, infinity edge, rooftop flight deck, aerial masterplan, and blue-hour finale.

## Camera presets

| Input | View |
|---|---|
| 1 | Pacific-facing cliffside hero view |
| 2 | Floating glass living pavilion |
| 3 | Engineering workshop and armor display |
| 4 | Infinity pool above the ocean |
| 5 | Rooftop flight deck |
| 6 | Aerial cliffside masterplan |
| 7 | Exposed coastal cliff face |

## Build & Run

```bash
cmake -S villa_showcase -B build-villa -DCMAKE_BUILD_TYPE=Release
cmake --build build-villa --parallel
./build-villa/luxury-villa
```

## Controls

| Input | Action |
|---|---|
| Left mouse drag | Orbit around the residence |
| Right / Middle drag or Arrow keys | Pan camera target |
| Mouse wheel | Zoom in / out |
| 1–7 | Camera presets |
| C | Play / stop the cinematic tour |
| D | Cycle daylight, golden hour, and starlit evening |
| Space | Pause / resume animations |
| T | Toggle procedural textures |
| H | Toggle HUD overlay |
| V | Toggle wireframe |
| R | Reset camera |
| Esc or Q | Quit |
