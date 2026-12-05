# RED//STORAGE

A black-and-red PS4 storage dashboard project.

## Current status

**Milestone 1 — portable storage core:** filesystem measurements, used-space calculations, editable local display profiles, and game-size estimates. GitHub Actions builds the portable core and runs its tests.

This is source code, not a signed or installable PS4 PKG. The PS4-native frontend and verified package pipeline are separate milestones.

## Features in the core

- Read filesystem capacity and available space from a configured mount point.
- Display real values in decimal TB (1 TB = 1,000,000,000,000 bytes).
- Calculate used TB and used-space percentage.
- Estimate storage for a chosen number of same-sized games and estimate how many fit.
- Save a separate editable display profile with custom total/free TB values.
- Validate profile values and persist them locally.
- Export actual filesystem measurements as JSON with `--json`.

## Important distinction

Changing a RED//STORAGE profile changes only what this app displays in its profile view. It does **not** change the physical drive, actual free space, or values shown by PS4 system Settings. Those values change only when real storage usage changes through legitimate file operations.

The portable reader currently checks `/user`, `/data`, then `/` and reports the first usable filesystem. The correct PS4 mount point still needs to be verified on the target firmware before the native app can claim its readings are PS4-accurate.

## Build the portable core

On a compatible C++17 development environment:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
./build/red-storage
```

To print machine-readable actual filesystem measurements:

```sh
./build/red-storage --json
```

The optional `scripts/run-termux.sh` helper is only for people who already use Android/Termux. It is not required for repository development: source changes and the portable CI build can be handled through GitHub.

## PS4 native build path

The planned target is the OpenOrbis PS4 toolchain. Its upstream documentation identifies the Clang/LLD toolchain, PS4 samples, SDL2 port, ELF/SELF conversion, and package-generation tools. See [docs/PS4_BUILD_PLAN.md](docs/PS4_BUILD_PLAN.md) before adding PS4-specific code.

The native build gate is the [PS4 toolchain smoke workflow](.github/workflows/ps4-toolchain-smoke.yml). It verifies the pinned OpenOrbis v0.5.4 archive, then attempts to build the upstream Hello World sample and package. Review [workflow runs](https://github.com/LJ-ctrl-gif/RED-STORAGE/actions/workflows/ps4-toolchain-smoke.yml) for the result. Any Hello World artifact is only a toolchain test—not RED//STORAGE. Only after that succeeds should the project add the controller-driven UI and produce a RED//STORAGE PKG.

## PS4 native interface draft

The `feature/ps4-sdl2-dashboard` branch contains an initial SDL2 dashboard source and a CI build attempt using the upstream OpenOrbis SDL2 sample as its package template. The interface includes dashboard, profile, calculator, and about screens with black/neon-red styling and controller page navigation. The profile is session-only, numeric editing currently expects a keyboard, and the calculator screen is still a placeholder. Filesystem paths are unverified candidates and must be compared with the PS4 Settings screen. See [ps4/README.md](ps4/README.md). No installable RED//STORAGE PKG is confirmed until the branch workflow succeeds.

## Project layout

- `src/storage.*` — read-only filesystem measurements and usage calculations.
- `src/profile.*` — editable profile persistence and validation.
- `src/calculator.*` — game-size estimates using decimal GB/TB.
- `src/main.cpp` — initial portable terminal frontend.
- `tests/core_tests.cpp` — portable core tests.
- `docs/PS4_BUILD_PLAN.md` — PS4 cross-compilation and packaging plan.
- `docs/UI_SPEC.md` — proposed controller-driven interface.

## Safety

The initial version is read-only with respect to game and system storage. The calculator is an estimate; updates, DLC, patches, and temporary installation space can increase real requirements. The app does not delete games, modify protected PS4 files, or falsify system storage information.
