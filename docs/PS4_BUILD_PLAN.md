# PS4 native build plan

## Selected toolchain

The project targets the [OpenOrbis PS4 toolchain](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain), an open-source homebrew toolchain that builds without Sony's official SDK.

Upstream documents:
- Clang and LLD as compiler/linker requirements.
- `OO_PS4_TOOLCHAIN` as the toolchain root environment variable.
- PS4 sample projects as the reference for project setup.
- SDL2 through the [OpenOrbis SDL-PS4 port](https://github.com/OpenOrbis/SDL-PS4).
- ELF/SELF conversion and package-generation tools, including `create-fself`, `create-gp4`, and LibOrbisPkg.

References:
- [OpenOrbis toolchain README](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain#readme)
- [OpenOrbis toolchain releases](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/releases)
- [OpenOrbis SDL-PS4](https://github.com/OpenOrbis/SDL-PS4)
- [Building Homebrew documentation](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/master/docs/MD/Building%20Homebrew.md)

Use a pinned release and verify its published digest before CI uses it. Do not use an unpinned `latest` download in a reproducible build. The exact release asset and checksum must be checked against the selected release before the workflow is committed.

## Build stages

1. Keep the portable C++ storage core independent from PS4-specific UI code.
2. Add a PS4 platform layer for storage mount discovery only after the target mount paths and APIs are verified against the selected toolchain and a real PS4.
3. Build a minimal upstream-style PS4 sample in a Linux x86_64 CI runner.
4. Add SDL2-based rendering and controller input using the upstream SDL-PS4 port. Keep all UI drawing and input handling behind a platform interface so the portable core remains testable.
5. Show measured filesystem values and the editable app-only profile in clearly separate panels.
6. Convert the test ELF to a PS4-compatible executable and package it using the documented upstream tools and required `sce_sys` metadata.
7. Publish a PKG artifact only when the workflow confirms that the package exists and passes basic structural checks.

## User-device workflow

The user can review the repository and make changes through GitHub on iPhone. No local terminal or Termux installation is required for reviewing source changes. GitHub Actions should perform compatible builds in CI. A PS4 PKG must not be advertised until the PS4-specific CI job has succeeded and the artifact has been verified.

## Storage behavior and safety

- Real filesystem measurements are read-only.
- Editable total/free TB values are app-only profile data.
- Profile edits must never claim to change physical capacity or the PS4 Settings storage display.
- Do not scan or delete protected system directories.
- Any future cleanup feature must be limited to clearly identified user-owned files, show exact targets and sizes, and require a separate confirmation before deletion.

## Current limitation

The portable Linux CI job validates the C++ core. The PS4 workflow downloads OpenOrbis v0.5.4, verifies its pinned SHA-256, builds the upstream Hello World smoke sample, then attempts the RED//STORAGE SDL2 frontend and PKG. It publishes the RED//STORAGE artifact only if that build succeeds. Check the [Actions runs](https://github.com/LJ-ctrl-gif/RED-STORAGE/actions/workflows/ps4-toolchain-smoke.yml); the build has not yet been confirmed successful. The native UI and remaining hardware checks are documented in [PS4_UI_IMPLEMENTATION.md](PS4_UI_IMPLEMENTATION.md). The filesystem mount candidates are not yet validated against PS4 internal-storage readings.
