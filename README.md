# Disable Criminal Profile

Switches the Criminal Profile off for Jason and Lucia in GTA VI story mode: every level of it, Psycho and Irredeemable
included. Nothing you do is counted any more, bad or good. A profile that is already bad goes back to clean, the
permanent last stage too.

It also takes the Criminal Profile off your screen: its popups and warnings, its one row on the Jason & Lucia page, and
the faces on the display you hold to switch character. The Jason & Lucia page itself and all other stats on it stay.

## You need

- GTA VI build 1.0.2.1. On any other build the mod does nothing and says so in the log.
- [ViceHook](https://github.com/0x000NULL/vicehook/releases) 0.12 or newer. It is not included.

## Install1. Nyxara v1.0.3 (compared with your 1.0.2 source)

WinError 5 when switching profiles

Cause: the save folder was set to Nyxara's own folder, so switching profiles tried to rename the folder it was running from (C:\Games\Nyxara -> Nyxara.old). I got the same error with the 1.0.1 program (as WinError 32, which is also in the logs). The new Nyxara.exe refuses that folder and turns the wrong setting off at the next start.

┌─────────────────────┬─────────────────────────────────────────────────────────────┐
│        File         │                           Change                            │
├─────────────────────┼─────────────────────────────────────────────────────────────┤
│ app/core.py         │ Refuses wrong save folders and repairs a wrong one at start │
├─────────────────────┼─────────────────────────────────────────────────────────────┤
│ app/saves.py        │ Safer copying, no half-finished copy left behind            │
├─────────────────────┼─────────────────────────────────────────────────────────────┤
│ app/config.py       │ Knows which folder Nyxara runs from                         │
├─────────────────────┼─────────────────────────────────────────────────────────────┤
│ app/bridge.py       │ Uses the new check and shows the message                    │
├─────────────────────┼─────────────────────────────────────────────────────────────┤
│ app/window.py       │ No longer overwrites settings it can't read                 │
├─────────────────────┼─────────────────────────────────────────────────────────────┤
│ app/web/js/pages.js │ The disclaimer now opens your mods                          │
└─────────────────────┴─────────────────────────────────────────────────────────────┘

WinError 5 when installing mods

┌─────────────────┬───────────────────────────────────────────────────────────────────────────────────────┐
│      File       │                                        Change                                         │
├─────────────────┼───────────────────────────────────────────────────────────────────────────────────────┤
│ app/deployer.py │ Moves files in use aside and skips locked ones; ViceHook stays when VISE is installed │
├─────────────────┼───────────────────────────────────────────────────────────────────────────────────────┤
│ app/state.py    │ Records which mod owns a file                                                         │
├─────────────────┼───────────────────────────────────────────────────────────────────────────────────────┤
│ app/util.py     │ Explains Windows errors in plain words                                                │
├─────────────────┼───────────────────────────────────────────────────────────────────────────────────────┤
│ app/ready.py    │ Waits for the game and Not this mod on the cards                                      │
└─────────────────┴───────────────────────────────────────────────────────────────────────────────────────┘

RPF Manager

┌──────────────────────────────────────────────────────┬───────────────────────────────────────────────────────────────────────────────────────────────────────────────┐
│                         File                         │                                                    Change                                                     │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ app/bridge_files.py                                  │ New today: Show in Explorer works for an archive inside another one. Also weapon wear and whole-weapon export │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ app/rpf.py                                           │ Passes weapon wear to the export                                                                              │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ app/web/js/model.js                                  │ Metal, roughness, see-through cloth, hair colours, dogs and cats                                              │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ app/web/js/detail.js, tools.js, rpf.js               │ As new / Used / Worn choice, also used by Export                                                              │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ rpf_engine/src/surface.rs                            │ Weapon and clothing materials, wear, dirt                                                                     │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ rpf_engine/src/zones.rs (new)                        │ Real colours for hats, nets, jewellery and animals                                                            │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ rpf_engine/src/hair.rs                               │ Hair, brows, lashes and fur                                                                                   │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ rpf_engine/src/roots.rs (new)                        │ Scalp, stubble and brow shade                                                                                 │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ rpf_engine/src/cover.rs                              │ Hides what clothes and hats cover                                                                             │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ rpf_engine/src/wardrobe.rs                           │ Accessories, and who wears what                                                                               │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ rpf_engine/src/model.rs                              │ All UV sets, vertex colours and material numbers                                                              │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ rpf_engine/src/main.rs, serve.rs, pso.rs, texture.rs │ Wear option, live view, reading presets, faster pictures                                                      │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ rpf_engine/src/vehicle.rs, weapon.rs, world.rs       │ Small adjustments to the new model data                                                                       │
├──────────────────────────────────────────────────────┼───────────────────────────────────────────────────────────────────────────────────────────────────────────────┤
│ assets/nyxara_engine.exe                             │ Rebuilt                                                                                                       │
└──────────────────────────────────────────────────────┴───────────────────────────────────────────────────────────────────────────────────────────────────────────────┘

1. Close the game.
2. Make a copy of your save. The clean profile becomes part of your next save, and removing the mod does not bring the
   old one back.
3. Copy `DisableCriminalProfile.asi` into your mods folder, the one that has `ViceHook.dll` in it, and not into a
   `scripts` folder. On VODKA it is `%LOCALAPPDATA%\VODKA\mods`.
4. Optional: copy `DisableCriminalProfile.ini` there too, to change the settings below.

To remove the mod, close the game and delete both files. The profile then counts again, starting from clean.

## Settings

| `DisableCriminalProfile.ini` | |
|---|---|
| `NoWitnessReports=1` | Witnesses do not report your crimes to the police (the default). `0` leaves them as in the normal game. The profile stays off either way. |
| `HideProfileUI=1` | The Criminal Profile is not shown anywhere listed above (the default). `0` leaves everything the game shows as it is. The profile stays off either way. |

Restart the game after a change.

## Check that it works

1. Load your story save and open `ViceHook.log` in the mods folder. You should see
   `Disable Criminal Profile 1.0.1: running, the profile is switched off, its popups are off`, and
   `... was at -63.0 (stage 0), put back to 0` if your profile was not clean.
2. The log should also have `taken off the Jason & Lucia page` and `taken off the character switch display`.
3. Commit a few crimes: no popup about your profile should come. Within a minute the log adds a line with the number of
   acts that were not counted and of popups that were not shown.
4. Open the Jason & Lucia page: the Criminal Profile row should be gone, and all other rows still there. Hold the button
   to switch character: there should be no profile face on either of them.

| `ViceHook.log` says | Meaning |
|---|---|
| Nothing about Disable Criminal Profile | The file is in the wrong folder, or ViceHook does not load |
| `made for game build 1.0.2.1 ... Doing nothing` | Your game is another build |
| `put back to 0 every frame (it could not be switched off)` | The backup way is used. The profile stays clean |
| `its popups are on (they could not be switched off)` | The game may still show popups about the profile |
| `could not be taken off the Jason & Lucia page` | The Criminal Profile row is still there. It stays at its clean level |
| `could not be taken off the character switch display` | The faces are still there. They stay at the clean one |
| Nothing about the character switch display | The game has not made that display yet, or makes it in another way. If you still see the faces, please report it |
| `the game did not keep ... at 0` | The game refused the change. Please report it |

## What it does not do

- It does not remove wanted stars.
- It does not touch the relationship between Jason and Lucia.
- It does not remove the Jason & Lucia page or any other stat on it, only the Criminal Profile row.
- It does not change the game's settings menu, which still has a switch for Criminal Profile notifications, or a few
  tips about Focus that mention the profile.
- It is for story mode only.

## How it works

The game calls the Criminal Profile "temperament": one number for each character (0 is clean, below 0 goes towards
Psycho) and a stage from 0 to 3, where 3 is permanent. The plugin works in two layers:

1. The game's two functions that judge an act and count it are replaced by ones that do nothing, so the number does not
   change and their notices are not sent. ViceHook only does this if the functions start with the expected bytes.
2. At every script tick it reads the number and the stage, and sets them to 0 if they are not. This cleans a save that is
   already bad, and keeps the profile clean even if the first layer is not possible.

What the game shows is taken away in three places (`HideProfileUI`):

- **Popups.** Every popup of the game goes through one queue. The ones with a text about the profile (124 texts) are
  refused there, the way the game refuses a popup itself. All others go through.
- **The Jason & Lucia page.** The script that fills the page adds its rows one by one. It skips the profile's row and
  gets "no level" for both characters. This changes three places in the game's memory, not in its files, and only if all
  three are as expected. They are put back when ViceHook unloads the mod.
- **The character switch display.** The game makes each face as a graphic with a name of its own. It gets an empty one
  instead.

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
