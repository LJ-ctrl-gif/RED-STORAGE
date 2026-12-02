# PS4 native build plan

## Selected toolchain

The project will target the OpenOrbis PS4 toolchain rather than inventing an SDK layout. The upstream project describes itself as an open PS4 homebrew toolchain that does not require Sony's official SDK.

- Upstream: https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
- Release selected for evaluation: v0.5.4
- Release asset: `toolchain-llvm-18.tar.gz`
- Upstream release asset size at the time this plan was written: approximately 159 MB.
- Upstream setup requires LLVM/Clang and LLD, and the `OO_PS4_TOOLCHAIN` environment variable.

The toolchain release must be downloaded and validated in CI before any RED//STORAGE PS4 binary is considered buildable. Pin the release URL and verify its SHA-256 before using it in a reproducible workflow.

## Build stages

1. Keep the portable C++ storage core independent from PS4-specific UI code.
2. Add a PS4 platform layer for storage mount discovery and controller input only after those APIs are verified against OpenOrbis headers and samples.
3. Add a controller-driven black/neon-red interface. The UI must show measured filesystem values and the editable app-only profile in clearly separate panels.
4. Cross-compile a minimal PS4 test application in GitHub Actions using a pinned OpenOrbis release.
5. Package only after the ELF-to-SELF conversion and package metadata steps have been verified against upstream samples.
6. Publish a PKG artifact only when the workflow confirms that the package exists and passes basic structural checks.

## User-device workflow

Android/Termux remains the editing and GitHub control environment. The PS4-specific cross-compilation should run on a compatible Linux x86_64 CI runner; the phone should not be expected to compile the PS4 SDK toolchain locally.

## Storage behavior and safety

- Real filesystem measurements are read-only.
- Editable total/free TB values are app-only profile data.
- The app must never claim that profile edits change physical capacity or the PS4 Settings storage display.
- Do not scan or delete protected system directories.
- Any future cleanup feature must be limited to clearly identified user-owned files, show the exact targets and sizes, and require a separate confirmation before deletion.

## Current limitation

This document is a build plan, not proof of a PS4 build. The current Linux CI job validates the portable C++ core only. No PS4 ELF, SELF, or PKG is being published yet.
