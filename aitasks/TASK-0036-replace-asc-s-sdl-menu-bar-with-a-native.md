# TASK-0036: Replace ASC's SDL menu bar with a native Mac menu

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0036 |
| **Short description** | Replace ASC's SDL menu bar with a native Mac menu |
| **Status**        | done <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | none |

## Motivation

Currently the menus use the Linux-based SDL framework: ASC's menu bar (*Global*, *Game*,
*Action*, *Info*, …) is drawn by ParaGUI on SDL inside the game window. This does not look good
on macOS. Therefore the menus are replaced with macOS compliant menus developed with Swift, so
that the game feels like a real Mac app (see README.md, *A real Mac app*). Mac players benefit
from menus that look and behave like those of every other Mac app.

## Task description

Replace ASC's in-game menu bar with menus in the Mac menu bar, developed in Swift (AppKit,
like the existing menus in `app/ASCforMac/MainMenu.swift`).

### Current state

- ASC defines its menu bar in `thirdparty/asc/source/asc-mainscreen.cpp` (class `Menu`, a
  ParaGUI `PG_MenuBar`, set up in `Menu::setup()`): 9 menus (*Global*, *Game*, *Action*,
  *Info*, *Message*, *Tools*, *View*, *Debug*, *Help*) with about 100 items. `addfield` adds a
  menu, `addbutton` adds an item with a user action `ua_…` (enum `tuseractions`), and selecting
  an item calls `executeUserAction()` (`thirdparty/asc/source/sg.cpp`, declared in `sg.h`).
- ASC's menu bar has **no availability**: all items are always enabled; each action checks for
  itself whether it can run (e.g. *Cancel Research* shows "you are not researching anything").
- ASC's keyboard shortcuts (e.g. `ctrl-s`, `F3`, digits) are only labels in the menu; the keys
  are handled by ASC's own keyboard handler in `asc-mainscreen.cpp`, independent of the menu.
- The Mac menu bar currently has the app menu (About, Licenses…, Quit) and the View menu
  (Enter Full Screen) from `app/ASCforMac/MainMenu.swift`.

### Target state

- **Menus:** the items of ASC's menu bar are available as native menus in the Mac menu bar;
  selecting an item triggers the same user action as in ASC. ASC's SDL menu bar is no longer
  shown in the game window, and the space it used is used by the game screen (no empty strip).
- **Structure** follows the macOS style guide (Apple's Human Interface Guidelines, *The menu
  bar*; user decision):
  - ASC's *Options* becomes *Settings…* (Cmd+,) in the app menu.
  - *Undo* and *Redo* go into an *Edit* menu.
  - ASC's *View* menu is merged into the existing View menu.
  - ASC's *Help* items (*Keys*, *Map Layer*, ASC's *About*) go into a *Help* menu; the app's
    *About ASC for Mac* in the app menu stays.
  - ASC's *Global* menu is dissolved (user decision): *Sound options* and *Email options*
    become *Sound Settings…* and *Email Settings…* in the app menu below *Settings…*;
    *Main menu* becomes *Main Menu…* at the top of the *Game* menu.
  - The other ASC menus (*Game*, *Action*, *Info*, *Message*, *Tools*, *Debug*) keep their
    names and order. Item names may be changed to Mac title case and `…` for items that open
    a dialog; the menu names, the item names and the mapping to ASC's items are documented.
- **Quit:** only the app's *Quit ASC for Mac* (Cmd+Q) stays, with its current behaviour
  (`doc/architecture.md`, *Clarifications from TASK-0013*); ASC's *Quit* item is dropped
  (user decision).
- **Debug menu:** ASC's *Debug* menu is shown only in Debug builds of the app, not in the
  released app (Release build; user decision).
- **Keyboard shortcuts** (user decisions): menu items get Cmd shortcuts instead of ASC's Ctrl
  shortcuts where they do not conflict with standard Mac shortcuts; single-key shortcuts
  (digits, ESC, F-keys, KP+/KP-) are not menu key equivalents. ASC's own keys, including the
  Ctrl shortcuts, keep working as before. This gives:

  | ASC item (ASC key)                      | Mac shortcut              |
  |-----------------------------------------|---------------------------|
  | Options                                 | Cmd+, (*Settings…*)       |
  | New Game (Ctrl+N)                       | Cmd+N                     |
  | Load game (Ctrl+L)                      | Cmd+O (Mac convention)    |
  | Load most recent game (Ctrl+Shift+L)    | Cmd+Shift+O               |
  | Save game (Ctrl+S)                      | Cmd+S                     |
  | Undo (Ctrl+Z) / Redo (Ctrl+Shift+Z)     | Cmd+Z / Cmd+Shift+Z       |
  | Run all pending tasks (Ctrl+T)          | Cmd+T                     |
  | new reminder (Ctrl+R)                   | Cmd+R                     |
  | Goto coordinate (Ctrl+G)                | Cmd+G                     |
  | show unit info / experience (Ctrl+1/2)  | Cmd+1 / Cmd+2             |
  | Cargo Summary (Ctrl+C)                  | none (Cmd+C is Copy)      |
  | Unit Summary (Ctrl+F)                   | none (Cmd+F is Find)      |
  | Quit (Ctrl+Q)                           | dropped, app's Cmd+Q      |

  Cmd+G and Cmd+T may be used because the app has no Find or font menu (user decision).
- **Unavailable menu items** are handled in conformance to the macOS style guide (Apple's
  Human Interface Guidelines, *Menus*): an item that cannot be used in the current game state
  stays in its menu and is shown dimmed (disabled) instead of being hidden, and it becomes
  available again as soon as the action is possible. Since ASC's menu has no availability (see
  above), the facade provides it from ASC's state, at least:
  - all ASC items are dimmed while one of ASC's modal dialogs is open (including ASC's main
    menu dialog), so that no action starts while another one is running;
  - items that need a game are dimmed while no map is loaded;
  - *Undo* and *Redo* are dimmed when there is nothing to undo or redo.

  Further availability rules may be added where ASC's state allows it cheaply; the rules are
  documented. Notes for the implementation: ASC has neither a query for "undo/redo possible"
  (`actions/actioncontainer.h` only offers `undo()`/`redo()`) nor a central count of open
  modal dialogs (dialogs run their own event loops, e.g. `ASC_PG_Dialog::RunModal()` in
  `paradialog.h`). A simple general rule is that ASC items are enabled only while ASC's main
  screen waits for input in its own event loop; anything else needs small marked additions in
  `thirdparty/asc/`. The dimming also prevents queued actions from reaching the event loop of a
  dialog.

### Constraints

- **Architecture:** the Swift app calls the ASC core only through the C++ facade (`facade/`),
  so triggering ASC's user actions and querying their availability need new facade functions.
- **Execution in ASC's main loop:** AppKit delivers menu actions while SDL processes the
  events, i.e. inside ASC's event handling. The facade must not run an action directly from
  the menu callback but queue it (e.g. as an SDL user event), so that ASC executes it in its
  own main loop, like a click on its own menu.
- Changes in `thirdparty/asc/` stay minimal, are marked with `asc-for-mac:` and listed in
  `doc/thirdparty.md`; ASC's own menu bar stays for other platforms (e.g. only disabled on
  macOS).
- **Architecture decision needed:** `doc/architecture.md` (*UI technology*) currently says
  that the in-game UI stays unchanged (ParaGUI on SDL2). This task deviates from it, so the
  user's decision must be recorded in `doc/architecture.md` (see `AGENTS.md`, *Conventions*).
- The UI test starts the app without the game (`--no-game`, see
  `app/ASCforMacUITests/MenuBarUITests.swift`); the new menus must exist in this mode too
  (with dimmed items), or the test is extended accordingly.

### Out of scope

Other parts of the in-game UI (dialogs, buttons, context menus on the map), ASC's keyboard
handling, and the map editor (`maped-mainscreen.cpp`), which is not part of the app.

## Acceptance criteria

- [x] The user's decision to replace ASC's SDL menu bar with Swift menus, with the decisions
      above (structure, shortcuts, Quit, Debug menu), is recorded in `doc/architecture.md`
      (*UI technology*).
- [x] Every item of ASC's menu bar in `Menu::setup()` of `asc-mainscreen.cpp` is available in
      the Mac menu bar, built in Swift with AppKit, except ASC's *Quit* and, in the Release
      build, the *Debug* menu; a documented table maps every ASC item to its Mac menu and item
      name and shortcut.
- [x] The menu structure follows the decisions above: *Settings…* (Cmd+,), *Sound
      Settings…* and *Email Settings…* in the app menu, no *Global* menu, *Main Menu…* at the
      top of the *Game* menu, *Undo*/*Redo* in the *Edit* menu, one *View* menu, a *Help* menu
      with ASC's help items.
- [x] The Debug menu is present in the Debug build and absent in the Release build.
- [x] The menu items have exactly the Mac shortcuts of the table in the task description, and
      ASC's own keys (Ctrl shortcuts, digits, ESC, F-keys) still work (checked at least with
      Cmd+S and Ctrl+S, Cmd+Z and Ctrl+Z).
- [x] Selecting a Mac menu item triggers the same action as the corresponding item of ASC's
      menu bar, executed in ASC's main loop (checked by playing at least: New Game, Load game,
      Save game, Undo, Vehicle types, Settings…).
- [x] Menu items that are unavailable in the current game state are handled in conformance to
      the macOS style guide: they stay visible and are dimmed, and they are enabled again when
      the action becomes possible (checked at least with *Undo* before and after a move, with
      all ASC items while an ASC dialog is open, and with the game items before a game is
      loaded).
- [x] ASC's SDL menu bar is no longer shown in the game window, in a window and in full screen,
      and the game screen uses the freed space.
- [x] The Swift app calls the ASC actions only through new functions of the facade.
- [x] Changes in `thirdparty/asc/` are minimal, marked with `asc-for-mac:` and listed in
      `doc/thirdparty.md`.
- [x] The UI test checks that the new menus exist in the Mac menu bar
      (`app/ASCforMacUITests/`), and the new facade functions have automated tests
      (`app/ASCforMacTests/FacadeTests.swift`); all tests pass.
- [x] `README.md` and the screenshots in it show the new menus where they showed ASC's menu bar.

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-11T14:06+0100 | open   | Task created  |
| 2026-12-11T14:18+0100 | in-work | Implementation started |
| 2026-12-11T15:57+0100 | done | All acceptance criteria and the Definition of Done are fulfilled |
