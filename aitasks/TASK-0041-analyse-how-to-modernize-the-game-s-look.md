# TASK-0041: Analyse how to modernize the game's look and feel

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0041 |
| **Short description** | Analyse how to modernize the game's look and feel |
| **Status**        | done <!-- One of: open, in-work, waiting, done, aborted -->   |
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

- [x] The analysis (current state, options, compatibility check and evaluation of each option) is documented in this task's file under a new section *Result*, including which data each option touches and whether it is exchanged with other systems.
- [x] For each option, it is stated whether it keeps the compatibility with the Linux releases on the network level, with the reason.
- [x] The user has chosen the options to be done; the choice is recorded in the *Result*.
- [x] For each chosen option there is a task in `aitasks/` (created with `scripts/tasks.sh new`), whose description states how the compatibility with the Linux releases is kept, and whose acceptance criteria include a check of it.
- [x] Decisions of the user that change the architecture are recorded in `doc/architecture.md`.

## Result

Analysis of 2026-12-14 (Debug build, full screen and window on a Retina display with 1920 x 1080
points; paths relative to `thirdparty/asc/`).

### Current state

- **Blurry everywhere.** ParaGUI draws the whole screen in software into one surface of a low
  logical size (screen size in points divided by ASC's display scaling, "Auto" gives 125 % here:
  1536 x 864), which SDL scales linearly to the window (`SDL_HINT_RENDER_SCALE_QUALITY "linear"`,
  `SDL_RenderSetLogicalSize`, `source/libs/paragui/src/core/pgapplication.cpp:219-224`). The window
  is not high-DPI (`SDL_WINDOW_ALLOW_HIGHDPI` is not set), so macOS scales it up by 2 once more.
  Text in dialogs and the small numbers in the unit panel are visibly soft, the unit images
  pixelated (factor 2.5 from the 48 x 48 px hex graphics to the screen pixels).
- **Dialogs:** the ParaGUI theme from the early 2000s: green marble texture, yellow text, grey
  title bars, small fixed fonts, buttons with bevels (e.g. the tip at start, the "incoming
  message" dialog, ASC's main menu). The theme comes from `data/dialog/asc2_dlg.theme` (XML),
  the images in `data/dialog/asc/` and one TTF `data/dialog/asc/font.ttf`, packed into the
  separate `asc2_dlg.zip` (not `main.ascdat`); many dialogs also have hard-coded colours and
  layout in C++.
- **Panels** (unit info, overview map, wind, buttons): dense, tiny icons and numbers from
  `data/icons/` (in `main.ascdat`).
- **Map:** 48 x 48 px hex graphics; map zoom 20-100 % only (`source/mapdisplay.cpp`), no
  enlargement.
- **Already native:** the Mac menu bar (TASK-0036), full screen and window (TASK-0027/0028), the
  About and Licenses windows, the system cursor, sound with SDL_mixer.
- **Bug seen on the way:** `CGameOptions::getDisplayScalingPercentage`
  (`source/gameoptions.cpp:370`) compares the index with `sizeof(displayScalingValues)` (bytes,
  24) instead of the number of entries (6).

### What is exchanged with other systems

Save games, PBEM files and network games contain the map and refer to unit, building, terrain
and object types by numeric ID (e.g. `source/vehicle.cpp:1019`, `source/loaders.cpp:545`); they
contain no type data and no images. They store the names and versions of the data packages
(`source/gamemap.cpp:349-355`); `PackageRepository::checkPackageDependency`
(`source/packagerepository.cpp:84`) refuses a game if a package is missing or older. Replays are
executed again with the local unit data, any difference in the stats gives "severe replay
inconsistency" (`source/replay.cpp:964`). The ASC version is stored per player; a higher version
only gives a warning (`source/turncontrol.cpp:309`). There are no checksums of data files or
images (the CRCs in `gamemap.cpp` are those of passwords). Consequence: **IDs, stats, rules and
package versions must stay identical to Linux; images, fonts, the dialog theme
(`asc2_dlg.zip`, never exchanged) and the rendering are presentation only.**

### Options and evaluation

| # | Option | Data touched (exchanged?) | Linux compatibility | Effort | Benefit | Changes in `thirdparty/asc/` | Architecture |
|---|--------|---------------------------|---------------------|--------|---------|------------------------------|--------------|
| A | **Sharp rendering on Retina:** high-DPI window, logical size and scaling chosen so that text and graphics are drawn at the display's pixel density (integer scale factors, nearest-neighbour for the hex graphics where the factor is an integer) | none (rendering) | kept: presentation only | small to medium | high: everything gets sharper | `pgapplication.cpp` `InitScreen`, possibly `sg.cpp` (marked; offer to ASC) | fits |
| B | **Modern font:** replace `font.ttf` by a modern, freely licensed font (e.g. under the SIL Open Font License), check sizes in the theme | `asc2_dlg.zip` (no) | kept | small | medium, high together with A | data only, or font in the app's resources | fits; licence check in `doc/thirdparty.md` |
| C | **Refreshed dialog theme:** flatter colours, less texture, larger margins in `asc2_dlg.theme` and `data/dialog/asc/` images | `asc2_dlg.zip` (no) | kept | medium (design work) | medium; hard-coded colours remain | data files, some C++ colours | fits |
| D | **Native settings windows:** game options and sound settings as SwiftUI windows (Settings, Cmd+,) through the facade, instead of the ParaGUI dialogs | the options file (local only) | kept | medium | medium, very Mac-like | small hook to open the native window instead (marked) | deviation: replaces in-game ParaGUI dialogs; user decision |
| E | **Native file panels:** load/save game with `NSOpenPanel`/`NSSavePanel` instead of ASC's file selector | none (file names only) | kept: same file format | small to medium | medium | hook in `source/dialogs/fileselector.cpp` (marked) | deviation as D |
| F | **Native start screen:** ASC's main menu (new game, load, continue PBEM, options) as a SwiftUI window | none | kept | medium | medium | hooks in `source/gamedialog.cpp` | deviation as D |
| G | **High-resolution graphics** for units, terrain and icons (96 px) as an overlay of images, without changing `main.ascdat` | images only; IDs, stats, package versions unchanged | kept only as an overlay; changing `main.ascdat` or its package version would break it | very large (thousands of images, new art and its licence, 48 px hex size is fixed in the code) | high | loader of images, hex size | large change; not recommended now |
| H | **Dark Mode** for the in-game UI | `asc2_dlg.zip` (no) | kept | medium | low: the theme is dark already | theme | — not recommended |

Not proposed: anything that changes unit or terrain data, rules, IDs or package versions in
`main.ascdat`/`pbp.ascdat`, or the format of save games (breaks Linux compatibility). The version
string `asc_release` stays as it is (a higher version gives Linux players a warning).

Relation to other tasks: TASK-0011 (SDL2 to SDL3) changes the high-DPI API
(`SDL_WINDOW_HIGH_PIXEL_DENSITY`); option A would be adapted there, which is little work.
TASK-0009 (network games) and TASK-0015 (compatibility test with real maps and save games) can
check that the created tasks keep the compatibility.

**Recommendation:** A and B first (small effort, the most visible effect, no deviation), then E
and D (native Mac feeling where the user deals with files and settings), C and F later, G and H
not now. In addition a small task for the bug in `getDisplayScalingPercentage` (offer to ASC).

### Decision of the user (2026-12-14)

The user chose the options A, B, C, D, E, F and G and the bug fix; H (Dark Mode) was not chosen.
Created tasks (all state how the compatibility with the Linux releases is kept and check it):

| Option | Task | Dependencies |
|--------|------|--------------|
| Bug fix | TASK-0047 Fix the index check of the display scaling option | none |
| A | TASK-0048 Sharp rendering on Retina displays | TASK-0047 |
| B | TASK-0049 Use a modern font in the game's dialogs | TASK-0048 |
| C | TASK-0050 Refresh the theme of the game's dialogs | TASK-0049 |
| G | TASK-0051 High-resolution graphics for units, terrain and icons (analysis and plan first) | TASK-0048 |
| E | TASK-0052 Native Mac panels to load and save games | none |
| D | TASK-0053 Native settings window for the game options | none |
| F | TASK-0054 Native start screen for the game | TASK-0052, TASK-0053 |

The decision to replace ParaGUI dialogs by native ones (D, E, F) is recorded in
`doc/architecture.md`, *UI technology*, "Decision from TASK-0041".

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
| 2026-12-14T17:04+0100 | in-work | Implementation started |
| 2026-12-14T17:08+0100 | waiting | Waiting for the user's choice of the options |
| 2026-12-14T17:12+0100 | in-work | The user chose the options A, B, C, D, E, F, G and the bug fix |
| 2026-12-14T17:14+0100 | done | All acceptance criteria and the Definition of Done are fulfilled |
