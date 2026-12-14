# TASK-0054: Native start screen for the game

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0054 |
| **Short description** | Native start screen for the game |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0052, TASK-0053 |

## Motivation

ASC's main menu (new game, continue mail game, load, save, supervise network game, options,
quit; `thirdparty/asc/source/gamedialog.cpp`) is a ParaGUI dialog in the style of the early
2000s. A native start screen (SwiftUI) would give the game a modern first impression. The user
chose this in TASK-0041; replacing ParaGUI dialogs by native ones is an architecture decision
recorded in `doc/architecture.md`, *UI technology*. It uses the native file panels (TASK-0052)
and the settings window (TASK-0053).

## Task description

1. Show ASC's main menu as a SwiftUI window (or sheet over the game) with the same entries, each
   calling the existing ASC function through the facade, through a minimal, marked hook in
   `gamedialog.cpp` on macOS; "Load" uses the native panel (TASK-0052), "Options" the settings
   window (TASK-0053).
2. Keep the behaviour of ASC's main menu: when it appears (e.g. *Game › Main Menu…*, at the
   start if ASC shows it), "Return to Game", and quitting with the question "Quit anyway?"
   while a game runs.
3. Document it in `doc/buildAndTest.md` and the hook in `doc/thirdparty.md`.

**Compatibility with the Linux releases on the network level** (user, TASK-0041): save games,
PBEM files and network games refer to units, buildings, terrain and objects by numeric ID and
store the names and versions of the data packages; replays are executed again with the local
unit data (see TASK-0041, *Result*). Therefore this task must not change IDs, stats, rules,
`main.ascdat`/`pbp.ascdat` and their package versions, the format of save games, or
`asc_release` in `thirdparty/asc/source/strtmesg.cpp`.

## Acceptance criteria

- [ ] *Game › Main Menu…* shows the native start screen with all entries of ASC's main menu; each entry does what it did before (checked in the running game with real mouse clicks).
- [ ] A UI test opens the start screen and checks its entries; `scripts/test-app.sh`, `scripts/test-ui.sh`, `scripts/test-sanitizers.sh` and `scripts/check.sh` pass.
- [ ] The compatibility with the Linux releases is kept: `git diff` of the task shows no change of `thirdparty/asc/data/` files packed into `main.ascdat` or `pbp.ascdat` (`data/files.txt`), of `.asctxt` files, of the save game format (`source/gamemap.cpp`, `source/loaders.cpp`) or of `asc_release`; a save game written before the change loads after it, and one written after it loads in a build without the change (checked by saving and loading in the running game).

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T17:13+0100 | open   | Task created  |
