# RED//STORAGE PS4 SDL2 frontend

This is the first native UI implementation draft for the OpenOrbis SDL2 sample layout.

## Current behavior
- 1920x1080 black dashboard with neon-red accents and four pages.
- SDL joystick navigation using the upstream SDL2 sample's observed button indexes.
- Read-only `statvfs` probing of candidate paths `/user`, `/data`, and `/`.
- Session-only custom total/free TB values. No persistent save path is assumed until a writable PS4 app-data location is verified.
- No deletion, system partition writes, or PS4 Settings spoofing.

## Known limitations
- The filesystem paths are candidates only. The app labels the path and explicitly warns that the reading must be compared with the PS4 Settings storage screen on the target firmware.
- Profile editing currently uses a USB keyboard for numeric input. Controller-based numeric keypad and persistent profile storage are follow-up tasks.
- Game calculator screen is a UI placeholder; calculation logic remains in the portable core.
- This is source code, not a verified PS4 package. CI must successfully compile and package this app before it is considered installable.

The CI workflow stages this source into the upstream OpenOrbis SDL2 sample so its known Makefile, package metadata, SDL dependencies, and assets are used as the build template.
