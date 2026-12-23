# Changelog

## 1.1 (2026-12-23)

### Changed
- The profile is switched off where the game counts it, instead of only being put back to clean afterwards. This covers
  every level, Psycho and Irredeemable included.
- The license is the PolyForm Noncommercial License 1.0.0.
- The log says whether the profile is switched off or only put back, and how many acts were not counted.

### Fixed
- The game could still show its short notice when an act counted against you. Those notices are blocked too.

### Kept
- The profile is still checked every frame. That cleans a save that is already bad, and is the backup if the profile
  cannot be switched off.

## 1.0 (2026-12-23)

### Added
- Keeps Jason's and Lucia's Criminal Profile at 0 by putting it back every frame, the permanent last stage included.
- Witnesses do not report your crimes. `NoWitnessReports=0` in `DisableCriminalProfile.ini` leaves them as in the normal
  game.
- Does nothing on another game build than 1.0.2.1, and says so in `ViceHook.log`.
