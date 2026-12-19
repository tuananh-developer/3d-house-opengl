# 3D House OpenGL

A C++17 / OpenGL repository containing the team's 3D house project and the standalone AURELIA luxury-villa showcase. Both executables share one top-level CMake configuration and one source root, while keeping their rendering modules separate.

## Projects

### 1. Team 3D House

A procedural house scene with walls, gable roof, chimney, door, windows, porch, environment, camera controls and a screen-space HUD.

Build and run:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target 3d-house-opengl --parallel
ctest --test-dir build --output-on-failure
./build/3d-house-opengl
```

### 2. AURELIA luxury-villa showcase

A standalone OpenGL architectural visualization with a multi-storey estate, detailed interiors, landscaped grounds, infinity pool, koi courtyard, supercar pavilion and cinematic camera tour.

Build and run from the repository root:

```bash
cmake -S . -B build-villa -DCMAKE_BUILD_TYPE=Release
cmake --build build-villa --target luxury-villa --parallel
./build-villa/luxury-villa
```

See [AURELIA showcase documentation](docs/aurelia-showcase.md) for architectural highlights and controls.

## Tech stack

| Area | Choice |
|---|---|
| Language | C++17 |
| Rendering API | OpenGL compatibility profile |
| Window and input | FreeGLUT |
| Utility library | GLU |
| Build system | CMake 3.16+ |
| CI | GitHub Actions |

> Both applications intentionally use the OpenGL fixed-function pipeline. They do not target the modern OpenGL core profile.

## Dependencies

### Fedora

```bash
sudo dnf install gcc-c++ cmake freeglut-devel mesa-libGL-devel mesa-libGLU-devel
```

### Ubuntu / Debian

```bash
sudo apt update
sudo apt install build-essential cmake freeglut3-dev libglu1-mesa-dev libgl1-mesa-dev
```

## Repository layout

```text
.
├── .github/
│   └── workflows/
├── docs/
│   ├── architecture.md
│   ├── aurelia-showcase.md
│   └── ...
├── include/house/                 # Team-house public interfaces
├── src/
│   ├── camera.cpp
│   ├── environment.cpp
│   ├── house.cpp
│   ├── main.cpp
│   ├── render_utils.cpp
│   └── villa_showcase/            # AURELIA implementation
│       ├── main.cpp
│       ├── math_types.hpp
│       ├── primitives.cpp
│       ├── primitives.hpp
│       ├── scene_env.cpp
│       ├── scene_env.hpp
│       ├── scene_villa.cpp
│       ├── scene_villa.hpp
│       ├── textures.cpp
│       └── textures.hpp
├── tests/
├── CMakeLists.txt
└── README.md
```

There is exactly one top-level `src/` directory. Both applications are declared as independent executable targets in the root `CMakeLists.txt`; AURELIA no longer needs its own project directory or duplicate CMake configuration.

## Documentation

- [Architecture](docs/architecture.md) — modules, render flow and coordinate conventions.
- [AURELIA showcase](docs/aurelia-showcase.md) — estate features, camera presets and controls.
- [Development setup](docs/development.md) — prerequisites, build commands and troubleshooting.
- [Roles and permissions](docs/roles-and-permissions.md) — team responsibilities and repository access model.
- [Team workflow](docs/team-workflow.md) — branch strategy, pull requests and reviews.
- [Branch protection](docs/branch-protection.md) — GitHub settings to protect main.
- [Roadmap](docs/roadmap.md) — current scope and technical priorities.
- [Contributing](CONTRIBUTING.md) — development and pull request standards.

## Contribution policy

**All changes must be merged through pull requests.** Direct pushes to `main` are not part of the team workflow. The repository's branch protection must also be enabled in GitHub Settings to enforce this server-side.

## License

MIT. See [LICENSE](LICENSE).
