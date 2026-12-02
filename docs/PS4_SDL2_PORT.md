# PS4 SDL2 interface port notes

This document records the upstream interfaces checked before writing the RED//STORAGE PS4 frontend. It is a reference, not a claim that the RED//STORAGE frontend already builds.

## Verified upstream sample structure

The OpenOrbis `samples/SDL2` project contains:
- A project source folder named `SDL2`.
- An SDL2 Makefile at the sample root.
- `sce_sys` package metadata and `sce_module` dependencies.
- Fonts and image assets under `assets`.
- A main loop that initializes SDL video and joystick support, creates a 1920×1080 window, creates a software renderer, polls SDL events, renders, and updates the window surface.

The sample links these PS4 libraries:
`libc`, `libkernel`, `libc++`, `libSceUserService`, `libSceVideoOut`, `libSceAudioOut`, `libScePad`, `libSceSysmodule`, `libSceFreeType`, `libSDL2`, and `libSDL2_image`.

For a RED//STORAGE interface that draws only vector shapes and a small built-in bitmap font, the project should avoid loading image and font libraries unless later assets require them.

## Controller input reference

The upstream SDL2 sample maps these joystick button indexes:
- Cross: 0
- Circle: 1
- Square: 2
- Triangle: 3
- L1: 4
- R1: 5
- Options: 9
- D-pad up: 13
- D-pad down: 14
- D-pad left: 15
- D-pad right: 16

Treat these as the sample's observed mapping, then verify them on the target controller and firmware. The UI must debounce repeated directional events and keep a visible focus indicator.

## RED//STORAGE screen plan

1. Dashboard: actual total, available, used, and used percentage, plus the filesystem path used for the measurement.
2. Profile editor: app-only custom total/free TB values. Save and reset must never alter the real filesystem or PS4 Settings.
3. Game calculator: estimate how many games of a selected size fit in measured available space.
4. Settings/About: refresh readings, display app version and measurement limitations.

Use near-black backgrounds, charcoal cards, white labels, and neon-red selection borders. Render for 1920×1080 with television safe margins.

## Storage measurement caution

The portable core currently tries `/user`, `/data`, then `/`. These are candidate paths, not verified PS4 storage semantics. Before labeling a value as the console's internal drive capacity, test the chosen mount on the target firmware and compare it with the console's own Storage screen. If the reader cannot identify the intended volume, show “Storage source not verified” rather than presenting another filesystem as the PS4 drive.

## Build gate

The separate PS4 smoke workflow first checks that the pinned OpenOrbis toolchain can build the upstream Hello World sample and package it. The RED//STORAGE SDL2 frontend should only be added to that pipeline after the sample job passes. The smoke-test Hello World package is not the RED//STORAGE application.
