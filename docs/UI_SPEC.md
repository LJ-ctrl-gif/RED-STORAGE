# RED//STORAGE — PS4 interface specification

## Visual direction

- Canvas: near-black (#050505).
- Panels: charcoal (#111111).
- Primary accent: neon red (#ff253a); secondary text: cool grey (#a7a7a7).
- Large numeric values, restrained glow, thin red separators, rounded cards.
- Designed for 1920×1080 television output with safe margins.

## Main dashboard

Header: RED//STORAGE wordmark, drive/source label, and measurement status.

Primary panel:
- Actual total capacity (TB)
- Actual available capacity (TB)
- Used capacity (TB)
- Used percentage with a horizontal usage bar

Secondary panel:
- Editable profile total (TB)
- Editable profile free (TB)
- Explicit label: “APP PROFILE — does not change PS4 Settings”

Navigation tiles:
- Dashboard
- Storage details
- Edit profile
- Game calculator
- Scan overview (read-only)
- Settings

## Controller interaction

- D-pad: move focus.
- Cross: activate the focused control.
- Circle: go back or cancel the current edit.
- L1/R1: switch dashboard sections.
- Options: open the compact settings/help overlay.

The selected tile must have a clear red focus outline. All actions must be reachable without a keyboard.

## Editable profile flow

1. Choose “Edit profile”.
2. Select Total TB or Free TB.
3. Enter a decimal value using an on-screen numeric keypad.
4. Validate that total is greater than zero and free is between zero and total.
5. Show a review screen with Save and Cancel.
6. Persist only the app profile; do not alter system storage settings.

## Accuracy and failure states

- Actual measurements and profile values must never share the same label or visual style.
- Show the filesystem mount/source used for a measurement.
- If the filesystem cannot be read, show “Storage unavailable” rather than invented or cached physical values.
- Show the last successful measurement time only if it is actually recorded.
- Do not imply a scan is running unless it is implemented.

## Acceptance checklist

- 1080p layout stays within TV safe areas.
- D-pad focus order is predictable and visible.
- Cross activates; Circle cancels/goes back.
- Decimal keypad rejects invalid values.
- Profile persists after app restart.
- Actual storage data comes from the verified PS4 filesystem mount.
- Editing the app profile does not affect PS4 system Settings.
