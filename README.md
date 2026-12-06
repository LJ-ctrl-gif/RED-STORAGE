# RED//STORAGE

A black-and-red PS4 storage dashboard project.

## Current status

**Milestone 1 — portable storage core:** filesystem measurements, used-space calculations, editable local display profiles, and game-size estimates. GitHub Actions builds the portable core and runs its tests.

**Milestone 2 — PS4 interface prototype:** an SDL2 dashboard, controller navigation, session-only profile editor, and game-size calculator are now in `ps4/`. The OpenOrbis workflow attempts both the upstream toolchain smoke test and a RED//STORAGE PKG build. Its result has not yet been verified.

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

The PS4 frontend is a native SDL2 prototype built against the OpenOrbis PS4 toolchain. See [docs/PS4_BUILD_PLAN.md](docs/PS4_BUILD_PLAN.md) and [docs/PS4_UI_IMPLEMENTATION.md](docs/PS4_UI_IMPLEMENTATION.md) for the build design and hardware-verification limits.

The [PS4 build workflow](https://github.com/LJ-ctrl-gif/RED-STORAGE/actions/workflows/ps4-toolchain-smoke.yml) verifies the pinned OpenOrbis v0.5.4 archive, builds the upstream Hello World smoke sample, and then attempts the RED//STORAGE ELF and PKG. Its result has not yet been verified. A Hello World artifact is only a toolchain test—not RED//STORAGE. Even a successful RED//STORAGE CI build must be tested on the target PS4 before release.

## Project layout

- `src/storage.*` — read-only filesystem measurements and usage calculations.
- `src/profile.*` — editable profile persistence and validation.
- `src/calculator.*` — game-size estimates using decimal GB/TB.
- `src/main.cpp` — portable terminal frontend.
- `ps4/RED_STORAGE/main.cpp` — SDL2 dashboard prototype for PS4.
- `ps4/Makefile` — OpenOrbis ELF and PKG build rules.
- `docs/PS4_UI_IMPLEMENTATION.md` — native UI behavior and verification limits.
- `tests/core_tests.cpp` — portable core tests.
- `docs/PS4_BUILD_PLAN.md` — PS4 cross-compilation and packaging plan.
- `docs/UI_SPEC.md` — proposed controller-driven interface.

## Safety

The initial version is read-only with respect to game and system storage. The calculator is an estimate; updates, DLC, patches, and temporary installation space can increase real requirements. The app does not delete games, modify protected PS4 files, or falsify system storage information.
