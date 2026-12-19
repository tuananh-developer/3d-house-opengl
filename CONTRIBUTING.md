# Contributing to AURELIA

Thanks for contributing. Keep changes focused, preserve the existing scene architecture and avoid unnecessary coupling between rendering modules.

## Main branch policy

All changes must enter `main` through a pull request.

1. Create a feature, fix or documentation branch from the latest `main`.
2. Commit the focused change on that branch.
3. Push the branch and open a pull request targeting `main`.
4. Wait for the build workflow and review.
5. Resolve review comments before merging.

Do not force-push or delete `main`. See [docs/branch-protection.md](docs/branch-protection.md) for the repository policy.

## Development setup

Install the dependencies for your platform and follow [docs/development.md](docs/development.md).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target luxury-villa --parallel
./build/luxury-villa
```

## Branch naming

Use one branch per focused change:

- `feature/<short-description>`
- `fix/<short-description>`
- `docs/<short-description>`
- `refactor/<short-description>`

## Commit messages

Use concise conventional commit messages:

- `feat: add estate scene details`
- `fix: correct camera preset transition`
- `docs: clarify build instructions`
- `refactor: extract reusable geometry`

## Pull request checklist

- [ ] The change has a clear, focused scope.
- [ ] CMake configures and the `luxury-villa` target builds.
- [ ] Interactive rendering has been checked when visual behavior changes.
- [ ] OpenGL state and shared scene interfaces remain consistent.
- [ ] Documentation is updated when setup or behavior changes.
- [ ] CI has passed.

Describe what changed, why it changed and how it was tested. Include screenshots for meaningful visual changes.
