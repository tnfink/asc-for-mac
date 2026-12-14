# TASK-0053: Native settings window for the game options

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0053 |
| **Short description** | Native settings window for the game options |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | none |

## Motivation

The game options and the sound settings are ParaGUI dialogs
(`thirdparty/asc/source/dialogs/editgameoptions.cpp`, `soundsettings.cpp`). A native settings
window (SwiftUI, opened with Cmd+, from the app menu) is what Mac users expect. The user chose
this in TASK-0041; replacing ParaGUI dialogs by native ones is an architecture decision recorded
in `doc/architecture.md`, *UI technology*. The options are only stored locally.

## Task description

1. Create a SwiftUI settings window (tabs e.g. General, Display, Sound) that reads and writes
   ASC's `CGameOptions` (and the sound settings) through new facade functions; changes take
   effect as in ASC's dialogs (some only after a restart, say so in the window).
2. Open it with *ASC for Mac › Settings…* (Cmd+,) and from ASC's own entries for the options
   (ASC's main menu "Options", the Mac menu item that opens them), through a minimal, marked hook
   on macOS; ASC's dialogs are no longer shown on macOS.
3. Document the window in `doc/buildAndTest.md` (Menus) and the hook in `doc/thirdparty.md`.

**Compatibility with the Linux releases on the network level** (user, TASK-0041): save games,
PBEM files and network games refer to units, buildings, terrain and objects by numeric ID and
store the names and versions of the data packages; replays are executed again with the local
unit data (see TASK-0041, *Result*). Therefore this task must not change IDs, stats, rules,
`main.ascdat`/`pbp.ascdat` and their package versions, the format of save games, or
`asc_release` in `thirdparty/asc/source/strtmesg.cpp`.

## Acceptance criteria

- [ ] Cmd+, and ASC's "Options" open the SwiftUI settings window; every option of ASC's game options and sound settings dialogs is there, and a changed value is stored in ASC's options file and used by the game (checked in the running game with real mouse clicks, e.g. the display scaling and the music volume).
- [ ] Swift Testing tests for the facade functions and a UI test that opens the window pass: `scripts/test-app.sh`, `scripts/test-ui.sh`, `scripts/test-sanitizers.sh`, `scripts/check.sh`.
- [ ] The compatibility with the Linux releases is kept: `git diff` of the task shows no change of `thirdparty/asc/data/` files packed into `main.ascdat` or `pbp.ascdat` (`data/files.txt`), of `.asctxt` files, of the save game format (`source/gamemap.cpp`, `source/loaders.cpp`) or of `asc_release`; a save game written before the change loads after it, and one written after it loads in a build without the change (checked by saving and loading in the running game).

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T17:13+0100 | open   | Task created  |
