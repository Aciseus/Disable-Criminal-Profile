# Disable Criminal Profile

Switches the Criminal Profile off for Jason and Lucia in GTA VI story mode: every level of it, Psycho and Irredeemable
included. Nothing you do is counted any more, bad or good. A profile that is already bad goes back to clean, the
permanent last stage too.

## You need

- GTA VI build 1.0.2.1. On any other build the mod does nothing and says so in the log.
- [ViceHook](https://github.com/0x000NULL/vicehook/releases) 0.12 or newer. It is not included.

## Install

1. Close the game.
2. Make a copy of your save. The clean profile becomes part of your next save, and removing the mod does not bring the
   old one back.
3. Copy `DisableCriminalProfile.asi` into your mods folder, the one that has `ViceHook.dll` in it, and not into a
   `scripts` folder. On VODKA it is `%LOCALAPPDATA%\VODKA\mods`.
4. Optional: copy `DisableCriminalProfile.ini` there too, to change the setting below.

To remove the mod, close the game and delete both files. The profile then counts again, starting from clean.

## Setting

| `DisableCriminalProfile.ini` | |
|---|---|
| `NoWitnessReports=1` | Witnesses do not report your crimes to the police (the default). `0` leaves them as in the normal game. The profile stays off either way. |

Restart the game after a change.

## Check that it works

1. Load your story save and open `ViceHook.log` in the mods folder. You should see
   `Disable Criminal Profile 1.1: running, the profile is switched off`, and
   `... was at -63.0 (stage 0), put back to 0` if your profile was not clean.
2. Commit a few crimes and open the Criminal Profile page: it should still be at its clean level. Within a minute the
   log adds a line with the number of acts that were not counted.

| `ViceHook.log` says | Meaning |
|---|---|
| Nothing about Disable Criminal Profile | The file is in the wrong folder, or ViceHook does not load |
| `made for game build 1.0.2.1 ... Doing nothing` | Your game is another build |
| `put back to 0 every frame (it could not be switched off)` | The backup way is used. The profile stays clean, but the game may still show its short notices |
| `the game did not keep ... at 0` | The game refused the change. Please report it |

## What it does not do

- It does not remove wanted stars.
- It does not touch the relationship between Jason and Lucia.
- The Criminal Profile page stays in the game's menu. It just never changes.
- It is for story mode only.

## How it works

The game calls the Criminal Profile "temperament": one number for each character (0 is clean, below 0 goes towards
Psycho) and a stage from 0 to 3, where 3 is permanent. The plugin works in two layers:

1. The game's two functions that judge an act and count it are replaced by ones that do nothing, so the number does not
   change and their notices are not sent. ViceHook only does this if the functions start with the expected bytes.
2. At every script tick it reads the number and the stage, and sets them to 0 if they are not. This cleans a save that is
   already bad, and keeps the profile clean even if the first layer is not possible.

The second layer uses the functions the game's own scripts use:

| Function | Does |
|---|---|
| `0xDBC5FD94E329B1B7`(character) | reads the number |
| `0x4FA3A918D3A62600`(character, number) | sets the number |
| `0x8E7E5529D775CC9F`(character) | reads the stage |
| `0xB99BA0E3611EFFBB`(character, stage) | sets the stage |
| `0x69669A8B7D0EE1ED`(ped, on) | stops witness reports about a ped |

`character` is `joaat("jason")` or `joaat("lucia")`.

## Build

    powershell -ExecutionPolicy Bypass -File src\build.ps1

You need Visual Studio 2022 or 2026 with "Desktop development with C++". `src\sdk` is the ViceHook 0.29.2 SDK.

## More

- [CHANGELOG.md](CHANGELOG.md): what changed in each version
- [CONTRIBUTING.md](CONTRIBUTING.md): reporting a problem, changing the mod, supporting a new game build
- [LICENSE.md](LICENSE.md): PolyForm Noncommercial License 1.0.0
- [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md): material by others

## License

[PolyForm Noncommercial License 1.0.0](LICENSE.md): you may use, change and share this mod for any noncommercial purpose.
When you share it, include the license and its `Required Notice:` line. Material by others keeps its own license, see
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

Not affiliated with Rockstar Games or Take-Two Interactive.
