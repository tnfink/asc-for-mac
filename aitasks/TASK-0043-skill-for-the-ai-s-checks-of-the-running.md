# TASK-0043: Skill for the AI's checks of the running game

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0043 |
| **Short description** | Skill for the AI's checks of the running game |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | none |

## Motivation

Many tasks need a check in the running game (e.g. TASK-0013, TASK-0027, TASK-0028, TASK-0036,
TASK-0039): eight tasks went to `waiting` for such a check by the user. Since TASK-0039, the AI
also does these checks itself, by starting the game, moving the mouse with real events and
taking screenshots. The way to do this is not written down in the project: the rule to use real
mouse clicks with pauses (TASK-0036: menu items chosen with the mouse did nothing, although all
accessibility clicks worked) exists only in the AI's personal memory, and a helper for real
mouse events was written anew in the session scratchpad. In TASK-0037, a Cmd+Q sent with
`System Events` reached the app in front (probably VS Code) instead of the game, which did not
quit. A skill makes these checks faster, repeatable and safe (review of the AI specs,
2026-12-14).

## Task description

1. **Script** `scripts/game-input.sh` (or a Swift script called by it, built with `swiftc` from
   Xcode) for real input to the running game, e.g.:
   - `move X Y` and `click X Y`: real mouse events (CGEvent) with a movement in steps and short
     pauses, as a person would do;
   - `key PID KEYS`: key presses sent only to the process with this PID (e.g. with
     `CGEvent.postToPid`), never to the app in front;
   - `size`: the size of the main screen in points (for converting screenshot coordinates).
   With a header comment, `--help`, and tests in `scripts/test.sh` for the command line handling
   (without sending real events).
2. **Skill** `skills/check-running-game/SKILL.md`, used when the running game is to be checked
   (e.g. by `implement-task` for a criterion "checked with the running game"):
   - start an own instance (`scripts/run.sh`, or the app binary with `--no-game` for checks
     without the game) and note its PID; never act on instances started by others;
   - screenshots with `screencapture` only of the game, only while it runs, stored in the
     session scratchpad, never in the repository (the user's permission is limited to this
     project);
   - real mouse clicks with pauses of a few seconds while a menu is open, in addition to
     accessibility clicks and shortcuts;
   - keystrokes only to the own PID; check which app is in front before any action that is
     not bound to a PID;
   - quit the game through its own menu or by its PID, and check that it ended;
   - how to read the state through the accessibility interface (e.g. `AXFullScreen`, the
     menu bar items) as a complement to screenshots;
   - what to report (what was checked, with which result).
3. Register the skill in the skills table of `AGENTS.md` and in `doc/swDevelopmentProcess.md`,
   and add the script to `doc/buildAndTest.md`.

Out of scope: automated UI tests (they are in `app/ASCforMacUITests/`, QA measure S6) and
changes to the game.

## Acceptance criteria

- [ ] `scripts/game-input.sh` exists, is executable, has a header comment and `--help`, and its tests in `scripts/test.sh` pass.
- [ ] `skills/check-running-game/SKILL.md` exists with the rules of the task description, and `scripts/check-consistency.sh` passes (skill registered in `AGENTS.md`).
- [ ] Following the skill, the AI starts the game, opens a menu and chooses an item with real mouse clicks, takes a screenshot of the result, and quits the game by its PID, without any key press or click reaching another app (checked by running it once).
- [ ] `doc/buildAndTest.md` lists the script, and `doc/swDevelopmentProcess.md` lists the skill.

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T11:24+0100 | open   | Task created  |
