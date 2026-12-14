# TASK-0052: Native Mac panels to load and save games

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0052 |
| **Short description** | Native Mac panels to load and save games |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | none |

## Motivation

Games are loaded and saved with ASC's own file selector, a ParaGUI dialog
(`thirdparty/asc/source/dialogs/fileselector.cpp`). Mac users expect the system's open and save
panels (with recent folders, search, tags, keyboard navigation). The user chose this in
TASK-0041; replacing ParaGUI dialogs by native ones is an architecture decision recorded in
`doc/architecture.md`, *UI technology*. Only the file name is exchanged with the core; the file
format stays the same.

## Task description

1. When ASC asks for a file to load or save a game (and a PBEM file, if it uses the same
   selector), show `NSOpenPanel`/`NSSavePanel` from the Swift app instead, through the facade
   (C++20, `facade/`) and a minimal, marked hook in `fileselector.cpp` (or its caller) on macOS;
   start in the directory and with the file types ASC uses (`.sav`, `.ascpbm` and others, check
   the code), and return the chosen path or "cancelled" to ASC.
2. Keep Cmd+O, Shift+Cmd+O and Cmd+S of the Mac menu (TASK-0036) working with the new panels.
3. Document the change in `doc/buildAndTest.md` and `doc/thirdparty.md`.

**Compatibility with the Linux releases on the network level** (user, TASK-0041): save games,
PBEM files and network games refer to units, buildings, terrain and objects by numeric ID and
store the names and versions of the data packages; replays are executed again with the local
unit data (see TASK-0041, *Result*). Therefore this task must not change IDs, stats, rules,
`main.ascdat`/`pbp.ascdat` and their package versions, the format of save games, or
`asc_release` in `thirdparty/asc/source/strtmesg.cpp`.

## Acceptance criteria

- [ ] Load Game, Save Game and (if it uses the file selector) Continue Mail Game show the Mac open/save panels in the running game, started from the Mac menu and from ASC's main menu; cancelling returns to the game (checked with real mouse clicks).
- [ ] A game saved through the new panel loads again through it, and its file is in ASC's save directory or the chosen one.
- [ ] Tests for the facade functions (Swift Testing) and, if possible, a UI test step pass: `scripts/test-app.sh`, `scripts/test-ui.sh`, `scripts/test-sanitizers.sh`, `scripts/check.sh`.
- [ ] The compatibility with the Linux releases is kept: `git diff` of the task shows no change of `thirdparty/asc/data/` files packed into `main.ascdat` or `pbp.ascdat` (`data/files.txt`), of `.asctxt` files, of the save game format (`source/gamemap.cpp`, `source/loaders.cpp`) or of `asc_release`; a save game written before the change loads after it, and one written after it loads in a build without the change (checked by saving and loading in the running game).

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T17:13+0100 | open   | Task created  |
