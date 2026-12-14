# TASK-0041: Analyse how to modernize the game's look and feel

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0041 |
| **Short description** | Analyse how to modernize the game's look and feel |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | none |

## Motivation

Currently the game looks really old (user). ASC's in-game UI (map, dialogs, buttons, fonts) is
drawn by ParaGUI on SDL2 in the style of the early 2000s, at a fixed logical screen size that
is scaled to the window (TASK-0028). Since TASK-0036, the menus are native Mac menus, but the
rest still looks unlike a current Mac app, although the app should behave like a native Mac
app (quality objective *Interaction capability*, `doc/qualityobjectives.md`). A more modern
look and feel makes the game more inviting for new players.

At the same time, the game must stay compatible with the Linux releases on the network level
(user), in line with the quality objective *Compatibility* (rated 4): network games, PBEM
files and save games must keep working with ASC on Linux.

## Task description

Analyse how the look and feel of the game could be improved, and create tasks to do this.

1. **Current state:** look at the running game (`scripts/run.sh`) in full screen and in a
   window, including the main screen, the panels, typical dialogs, the startup screen and the
   fonts, and note what looks old (e.g. low resolution, blurry scaling on Retina displays,
   fonts, colours, dialog style, icons, cursor, animations). Keep screenshots in the session
   scratchpad only. Operate the game with real mouse events and pauses, and end it by its
   process ID, not with keystrokes sent by `System Events` (they can reach another app, see
   TASK-0043).
2. **Options:** collect ways to improve it, from small to large, for example:
   - rendering: sharper scaling on Retina displays, higher logical resolution, scaling
     filter, ASC's display scaling setting;
   - theme: ParaGUI's theme (colours, fonts, widget images in ASC's data);
   - graphics: new or upscaled images for the UI (and possibly units and terrain);
   - native UI: more parts in AppKit/SwiftUI (e.g. Settings, the startup screen, file
     dialogs, information windows) instead of ParaGUI dialogs, in line with the rationale
     "prepares the future design with a pure SwiftUI GUI layer" in `doc/architecture.md`,
     *UI technology*;
   - Mac conventions: e.g. sound, pointer, window behaviour, Dark Mode.
3. **Compatibility on the network level:** for each option, check whether it can affect the
   compatibility with the Linux releases: what ASC exchanges with other systems in network
   games, PBEM files and save games (game data, unit and terrain definitions, checksums or
   versions of the data that ASC compares between players), and which changes only affect the
   presentation. Starting points in `thirdparty/asc/source/`: the version in `strtmesg.cpp`,
   reading and writing a game in `gamemap.cpp`, the network code in `networksupervisor.cpp` and
   `legacynetworkloaders.cpp`, and the loading of the game data (`main.ascdat`). Options that
   would break this compatibility are not proposed, or only with an explanation of what would
   break. Take into account the open TASK-0009 (network games) and TASK-0015 (compatibility test
   with real maps and save games), which can check the compatibility of the created tasks.
4. **Evaluation:** for each option, estimate the effort and the visible benefit, the licence
   of any new graphics or fonts (they must be distributable with the app, see
   `doc/thirdparty.md`, *Licence analysis*), the changes needed in `thirdparty/asc/` (minimal
   and marked), and whether it deviates from `doc/architecture.md` (the in-game UI stays
   ParaGUI on SDL; changing this needs the user's decision). Also consider the open TASK-0011
   (SDL2 to SDL3).
5. **Decide with the user:** present the options with the evaluation and a recommendation,
   and let the user choose which ones to do.
6. **Create tasks** for the chosen options with the skill `add-task`, one task per piece of
   work, linked by dependencies; record user decisions that change the architecture in
   `doc/architecture.md`.

Out of scope: implementing the improvements (they are done in the created tasks) and changes
to the game rules or the game data that are exchanged with other systems.

## Acceptance criteria

- [ ] The analysis (current state, options, compatibility check and evaluation of each option) is documented in this task's file under a new section *Result*, including which data each option touches and whether it is exchanged with other systems.
- [ ] For each option, it is stated whether it keeps the compatibility with the Linux releases on the network level, with the reason.
- [ ] The user has chosen the options to be done; the choice is recorded in the *Result*.
- [ ] For each chosen option there is a task in `aitasks/` (created with `scripts/tasks.sh new`), whose description states how the compatibility with the Linux releases is kept, and whose acceptance criteria include a check of it.
- [ ] Decisions of the user that change the architecture are recorded in `doc/architecture.md`.

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T09:58+0100 | open   | Task created  |
