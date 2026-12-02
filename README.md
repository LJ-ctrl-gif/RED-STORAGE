# RED//STORAGE

A black-and-red PS4 storage dashboard project.

## Current status

**Milestone 1 — storage core:** portable C++ storage measurement, used-space calculations, and editable local display profiles. GitHub Actions builds the portable core and runs its tests.

This repository is under active development. The current milestone is source code, not a signed or installable PS4 PKG. A PS4-specific frontend and a verified OpenOrbis build pipeline are separate milestones.

## What it will do

- Read real filesystem capacity and available space from a configured mount point.
- Display real values in decimal TB (1 TB = 1,000,000,000,000 bytes).
- Calculate used TB and used-space percentage.
- Estimate space for a chosen number of same-sized games and estimate how many fit in measured free space.
- Let the user save a separate editable display profile (custom total/free TB values).
- Keep profile values separate from measured filesystem values.
- Validate profile values and persist them locally.
- Add a PS4-native interface and verified package build after the core is tested.

## Important distinction

Changing a RED//STORAGE profile changes only what this app displays in its profile view. It does **not** change the physical drive, free space, or the values shown by the PS4 system Settings. Those change only when real storage usage changes through legitimate file operations.

The initial storage reader checks `/user`, `/data`, then `/` and reports the first usable filesystem. The mount point can be overridden with `RED_STORAGE_MOUNT`. These candidate mount points still need to be verified on the target PS4 firmware.

## Build and run on Termux (core smoke test)

```sh
pkg update -y
pkg install -y git clang cmake make
git clone https://github.com/LJ-ctrl-gif/RED-STORAGE.git
cd RED-STORAGE
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
ctest --test-dir build --output-on-failure
./build/red-storage
```

You can also run `bash scripts/run-termux.sh` from the repository root to configure, build, test, and launch in one step. To get a machine-readable report of the actual filesystem measurement, run `./build/red-storage --json`. The output contains a `source` field set to `actual_filesystem`, byte counts, decimal TB values, and used percentage. It never includes the editable display profile in that report.\n\nThis validates the portable core on Android/Termux. It does **not** create a PS4 PKG.

## Project layout

- `src/storage.*` — read-only filesystem measurements and usage calculations.
- `src/profile.*` — editable profile persistence and validation.
- `src/calculator.*` — game-size estimates using decimal GB/TB.
- `scripts/run-termux.sh` — one-command Termux build, test, and launch helper.
- `src/main.cpp` — initial interactive terminal frontend.
- `tests/core_tests.cpp` — portable core tests.
- `docs/PS4_BUILD_PLAN.md` — PS4 cross-compilation and packaging plan.

## Safety

The initial version is read-only with respect to game and system storage. The game calculator is an estimate only; updates, DLC, patches, and temporary installation space can increase real requirements. It does not delete games, modify protected PS4 files, or falsify system storage information.
