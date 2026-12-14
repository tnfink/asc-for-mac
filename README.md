# ASC for Mac

**Advanced Strategic Command (ASC)**, the free turn-based strategy game, now runs natively on
your Mac.

![ASC for Mac in full screen: the start map with the open Game menu in the Mac menu bar, the overview map and the unit information](doc/images/start-map.jpg)

## The game

Command an army on land, at sea and in the air. ASC is a turn-based strategy game in the
tradition of the classic *Battle Isle* series: you move your units across a hex map, attack
with tanks, artillery, ships and aircraft, capture buildings, build new units in your
factories, research new technologies and manage your resources, one turn at a time.

![Close-up of the hex map: blue units facing a red unit at a lake](doc/images/battle.png)

- **Campaigns and single maps** against the computer, including a tutorial that teaches the
  basics.
- **Several players** on one Mac (hot seat) or by e-mail (play by e-mail).
- **The original game**, unchanged: ASC for Mac uses the same game code, maps and campaigns as
  ASC on Windows and Linux (website: <https://www.asc-hq.org>).
- **A real Mac app**: the game's menus in the Mac menu bar, with the usual shortcuts such as
  *Cmd+S* to save, full screen or a window (switch with *Ctrl+Cmd+F*), a
  download signed by the developer and notarized by Apple, free and open source under the GPL.

## Install and start

**Requirements:** a Mac with Apple Silicon and macOS 27 or newer.

1. Download the disk image `ASC-for-Mac-<version>.dmg` (e.g.
   `ASC-for-Mac-2.6.99.0-mac1.dmg`) from the
   [Releases page](https://github.com/tnfink/asc-for-mac/releases).
2. Open the `.dmg`. Its window shows the app `ASCforMac` and a link to *Applications*.
3. Drag `ASCforMac` onto *Applications*, then eject the disk image.
4. Start `ASCforMac` from the Applications folder.

At the first start:

- macOS asks once whether to open an app downloaded from the internet; choose *Open*. The app
  is signed and notarized by Apple, so there is no other warning.
- The app shows a short agreement: ASC for Mac is free software under the GNU General Public
  License and comes without warranty. *Show Licence* shows the licence, *Accept* starts the game,
  *Decline* quits.

The game then starts in full screen with ASC's start map. Its menus are in the Mac menu bar,
which appears when you move the pointer to the top edge of the screen (*Ctrl+Cmd+F* or
*View › Enter Full Screen* switches between full screen and a window). Save games and settings are stored in
`~/Library/Application Support/asc-for-mac/`.

## Why this port

ASC has been developed for Windows and Linux for many years, but there was no version for the
Mac. ASC for Mac brings the original game to current Macs as a native app, without changing the
game itself. It is distributed outside Apple's App Store, under the same open-source licence as
ASC (GPL).

## Built with Claude

ASC for Mac was built with the AI coding assistant **Claude** (Claude Code), using the project
template [ai-assisted-project-template](https://github.com/tnfink/ai-assisted-project-template).
The template's process (tasks in `aitasks/`, documentation in `doc/`, quality checks and tests)
is described in *Development* below.

## License

The project's own code (`app/`, `facade/`, `scripts/`, `core/`, `cmake/`) is licensed under
the GNU General Public License, version 2 or (at your option) any later version
(GPL-2.0-or-later), the same as ASC; the license text is in [`LICENSE`](LICENSE). The app as a
whole, including ASC and the libraries it contains, is distributed under GPL-2.0-or-later. The
licenses of all components are listed in the app (menu *ASC for Mac › Licenses…*) and in
[`doc/thirdparty.md`](doc/thirdparty.md).

## Development

### Prerequisites

The required tools and their setup are described in
[`doc/developerInfrastructure.md`](doc/developerInfrastructure.md). In addition, you need an
**AI coding assistant** (e.g. Claude Code, Codex, Copilot or Cursor). Its instructions are in
[`AGENTS.md`](AGENTS.md).

### Build, test and run

Build, test, check and start the app with the scripts in `scripts/`, e.g. `scripts/build.sh`,
`scripts/test-app.sh`, `scripts/check.sh` and `scripts/run.sh`. All commands are described in
[`doc/buildAndTest.md`](doc/buildAndTest.md).

### Working with tasks

Work is planned as tasks in [`aitasks/`](aitasks/) and follows the process in
[`doc/swDevelopmentProcess.md`](doc/swDevelopmentProcess.md):

1. **Create tasks** from a requirement with the skill `add-task`: `/add-task <what needs to be done>`.
2. **Review a task** before implementing it with the skill `improve-task`:
   `/improve-task TASK-<NNNN>`.
3. **Implement it** with the skill `implement-task`: `/implement-task TASK-<NNNN>`. The AI checks
   the Definition of Ready, works on the task, verifies the acceptance criteria and the
   Definition of Done, and marks it `done`.
4. **Review the results** and repeat.

In assistants without slash commands, ask e.g. "implement TASK-0003".

Show the current tasks and change their status:

```bash
scripts/tasks.sh list          # all tasks
scripts/tasks.sh list open     # only open tasks
scripts/tasks.sh list -deps    # all tasks with their dependencies
scripts/tasks.sh new "Short description"
                               # create a new task
scripts/tasks.sh status TASK-0003 waiting "Waiting for the user's ratings"
                               # change the status (recorded in the task's history)
scripts/tasks.sh help          # all commands
```

Each task has a status (`open`, `in-work`, `waiting`, `done`, `aborted`) and a history of all
status changes. Task numbers never change; the order of the tasks is defined by their
dependencies.
