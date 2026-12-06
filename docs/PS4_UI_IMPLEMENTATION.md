# PS4 interface prototype

The first SDL2-based PS4 frontend lives in `ps4/`. It follows the project layout and package rules used by the upstream OpenOrbis SDL2 sample.

## Implemented screens

- Dashboard: total, available, and estimated used bytes for the first readable filesystem candidate.
- Profile: editable app-only total/free values in 0.1 TB increments.
- Calculator: game size in 5 GB increments and game count, with an estimated total.
- About: clear limitations and safety behavior.

The interface uses a small built-in 5x7 bitmap font, software-rendered SDL2 shapes, a 1920x1080 layout, black panels, and neon-red focus borders. It does not need external font or image libraries at runtime.

## Controller

Navigation uses the button indexes shown in the OpenOrbis SDL2 sample's `Game.h`: Cross 0, Circle 1, Options 9, D-pad up 13, down 14, left 15, and right 16. The dashboard menu uses left/right, Cross selects, Circle returns, and Options returns to the dashboard. Verify this mapping on the actual DualShock 4 and target firmware before release.

## Build pipeline

The PS4 GitHub Actions workflow downloads and checksum-verifies the pinned OpenOrbis toolchain. It first builds the upstream Hello World smoke sample, then copies the upstream SDL2 sample's package icon, information module, and dependency modules into the build workspace before building `ps4/Makefile`.

The workflow publishes `RED-STORAGE-PS4.pkg` only if the RED//STORAGE build succeeds. The upstream Hello World package remains a separate toolchain-only artifact.

## Known limitations - do not treat as release-ready

- The `statvfs` probe checks `/user`, `/data`, and `/`. The first readable filesystem is shown with its path, but its relationship to PS4 internal-storage capacity has not been verified on hardware.
- The profile is session-only in this first native UI. A persistent PS4 save location must be validated before enabling disk writes.
- No PS4 system settings, protected files, game data, or storage contents are modified or deleted.
- A successful CI build verifies compilation and package creation, not runtime compatibility. Test display, controller input, storage readings, and launch behavior on the target PS4 before calling the app complete.
