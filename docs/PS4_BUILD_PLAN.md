# PS4 native build plan

## Selected toolchain

The project will target the OpenOrbis PS4 toolchain rather than inventing an SDK layout. Upstream describes it as a homebrew toolchain that builds without Sony's official SDK.

- Upstream: https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
- Latest release checked: v0.5.4
- Release page: https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/releases/tag/v0.5.4
- Asset: `toolchain-llvm-18.tar.gz`
- Exact asset size: 158,688,666 bytes
- Published SHA-256 digest: `3c7cd5bb593ca74fa1c13fd59f3938dc0fc07985167f7275063019e63abe4526`
- Required environment variable: `OO_PS4_TOOLCHAIN`
- Upstream documents Clang and LLD as compiler/linker dependencies.

The asset URL and digest above were read from the upstream GitHub release metadata. CI must download that exact asset and verify the digest before using it. Never use an unpinned "latest" download in a reproducible build.

## Verified upstream sample layout

The upstream `samples/hello_world` directory contains a Makefile, README, application source directory, assets, and `sce_sys` metadata directory. Use this sample as the reference for the first PS4 cross-build. Do not copy an assumed Makefile or package command into this project without checking the pinned release archive itself.

Upstream sample: https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/tree/master/samples/hello_world

## Build stages

1. Keep the portable C++ storage core independent from PS4-specific UI code.
2. Add a PS4 platform layer for storage mount discovery and controller input only after those APIs are verified against OpenOrbis headers and samples.
3. Add a controller-driven black/neon-red interface. The UI must show measured filesystem values and the editable app-only profile in clearly separate panels.
4. Add a CI job that downloads the pinned OpenOrbis asset, verifies SHA-256, and builds a minimal upstream-style PS4 test application.
5. Port RED//STORAGE incrementally after the minimal PS4 test application builds. Confirm storage APIs and controller input against the pinned toolchain headers.
6. Package only after the ELF-to-SELF conversion and package metadata steps have been verified against upstream samples.
7. Publish a PKG artifact only when the workflow confirms that the package exists and passes basic structural checks.

## User-device workflow

Android/Termux remains the editing and GitHub control environment. The PS4-specific cross-compilation should run on a compatible Linux x86_64 CI runner; the phone should not be expected to compile the PS4 toolchain locally.

## Storage behavior and safety

- Real filesystem measurements are read-only.
- Editable total/free TB values are app-only profile data.
- The app must never claim that profile edits change physical capacity or the PS4 Settings storage display.
- Do not scan or delete protected system directories.
- Any future cleanup feature must be limited to clearly identified user-owned files, show the exact targets and sizes, and require a separate confirmation before deletion.

## Current limitation

This document is a build plan, not proof of a PS4 build. The current Linux CI job validates the portable C++ core only. No PS4 ELF, SELF, or PKG is being published yet.
