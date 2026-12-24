# Contributing

## Reporting a problem

Say what you did, what happened and what you expected, with:

- your game build, launcher and ViceHook version;
- the lines with `Disable Criminal Profile` from `ViceHook.log`. If you post the whole log, look through it first: it can
  hold your Windows user name.

## Changing the mod

You need Windows and Visual Studio 2022 or 2026 with "Desktop development with C++". Everything is in
`src/DisableCriminalProfile.cpp`. Build it with

    powershell -ExecutionPolicy Bypass -File src\build.ps1

which writes `DisableCriminalProfile.asi` in the main folder.

- One change at a time, and say first what you want to do if it is more than a small fix.
- Only call game functions whose arguments are known. A wrong argument list crashes the game.
- Call them on the script thread, and not before a save is loaded: the profile functions crash without one.
- Leave the relationship between Jason and Lucia alone. It uses the same rule table as the Criminal Profile, so do not
  switch the profile off by clearing that table.
- Give back what you change when ViceHook unloads the plugin.
- The game runs its scripts on several threads. Change a script in memory with one write that is complete in itself.
- Story mode only. Nothing that touches online play.
- Do not change files in `src/sdk`. They are ViceHook's.
- Add a line to [CHANGELOG.md](CHANGELOG.md).

## Supporting a new game build

These values at the top of the `.cpp` belong to build 1.0.2.1 and have to be found again:

| Name | What it is |
|---|---|
| `kBuild` | The number ViceHook's `getGameVersion` gives for the build |
| `kCharacters` | Where the game keeps the pointer to its table of characters |
| `kJudge`, `kJudgeStart` | The function that decides what an act is worth, and its first bytes |
| `kCount`, `kCountStart` | The function that changes the number, and its first bytes |
| `kMessageText`, `kMessageTextStart` | The function that takes a text out of a popup a script sends, and its first bytes |
| `kQueueMessage`, `kQueueMessageStart` | The function every popup goes through, and its first bytes |
| `profilePopup` | Where each kind of popup keeps the label of its text |
| `kTextTable` | The function table a text of the game starts with |
| `kProfileLabels` | The labels of the texts about the profile. New ones can come with a new build |
| `kMakeGraphic`, `kMakeGraphicStart` | The function that makes a graphic from its name, and its first bytes |
| `kScripts` | Where the game keeps its list of scripts |
| `pageEdits` | The places in the script `gamemodes` that show the profile on the Jason & Lucia page, what is there, and the jumps |

Never remove the check of the build or of the first bytes. They keep the mod from changing the wrong place.

## Testing

There are no automatic tests in this folder. Try a change in the real game, with a copy of your save:

1. Load a save. `ViceHook.log` should say `the profile is switched off`.
2. Commit crimes as Jason and as Lucia. No popup about the profile should come, and other popups still should.
3. Open the Jason & Lucia page: no Criminal Profile row, and all other rows still there. Hold the button to switch character: no faces.
4. Set `HideProfileUI=0` and restart: the row and the faces are back, at their clean level.
5. Load a save with a bad profile. It should go back to clean.
6. Save, load again, and play a mission to see that nothing else changed.

Say in your change what you tried, and on which launcher and ViceHook version.

## License

Your contribution goes under the project's
[PolyForm Noncommercial License 1.0.0](LICENSE.md). Only add material you may share, list anything by
others in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md), and never add files or code taken from the game.
