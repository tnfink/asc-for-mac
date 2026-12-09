# TASK-0034: Make the README inviting for visitors, with screenshots

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0034 |
| **Short description** | Make the README inviting for visitors, with screenshots |
| **Status**        | done <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | none |

## Motivation

`README.md` is the first page a visitor of <https://github.com/tnfink/asc-for-mac> sees.
Currently it contains the chapters "Problems solved" and "Features", which are not of interest
for a visitor (user). The page should make a visitor interested to try the game. Screenshots
are always helpful to create curiosity (user).

## Task description

1. Remove the chapters **Problems solved** and **Features** from `README.md` and delete their
   content; it is not moved to another document (user decision in the review of this task,
   2026-12-09).
2. Reword the sentences that say these chapters are in `README.md`, so that they no longer
   mention the problems solved and the features: `AGENTS.md` (section *About this project*:
   "The domain, the problems solved and the features of the application are described in
   `README.md`") and `doc/swDevelopmentProcess.md` ("The domain, problems and features of the
   application are described in the central `README.md`"). The references "see `README.md`"
   in `doc/context.md`, `doc/qualityobjectives.md` and `doc/architecture.md` point to the
   description of the game and stay. `scripts/init-project.sh` writes the same sentence for
   new projects of the template; leave it unchanged.
3. Review the whole page so that a visitor is interested to try the game: e.g. the order of the
   chapters (what the game is and why it is fun first, then how to install and start it), a
   short and lively description of the game, and whether the chapters **Domain** and **Built
   with Claude** and the development part belong at the top or further down. Keep the
   information visitors need: requirements, download link, install and start, licence. Keep the
   facts correct (e.g. the game itself is unchanged, ASC's features as described on
   <https://www.asc-hq.org>); do not promise features the app does not have.
4. Add screenshots of the running game (asc-for-mac on macOS, e.g. the start map in full screen
   with the menu bar, a battle or a unit's movement, the strategic map) to `README.md`. The AI
   takes them itself (user decision): it starts the app built from this repository (e.g. with
   `scripts/run.sh`) and captures the screen (e.g. with macOS's `screencapture`), choosing
   scenes it can reach reliably; the user chooses which screenshots to use in the review
   (step 5). Store them as PNG or JPEG in `doc/images/` and reference them with relative
   links, so they are shown on GitHub. Keep each file below 1 MB and give every image an
   alternative text. Screenshots must show only the game window, no other content of the
   screen.
   (Changed during the implementation, user decision of 2026-12-09: macOS refused the
   AI's screen capture because the terminal has no Screen Recording permission, so the user
   takes the screenshots.)
5. Show the changed `README.md` and the screenshots to the user and apply the user's feedback
   before completing the task.

Out of scope: changes to the app or the game, a website other than the GitHub page, the
release notes of the GitHub releases.

## Acceptance criteria

- [x] `README.md` has no chapters "Problems solved" and "Features" (`grep -n "^## Problems solved\|^## Features" README.md` finds nothing).
- [x] `AGENTS.md` and `doc/swDevelopmentProcess.md` no longer say that the problems solved and the features are described in `README.md` (`grep -n "problems" AGENTS.md doc/swDevelopmentProcess.md` finds no such sentence); `scripts/init-project.sh` is unchanged.
- [x] `README.md` contains at least one screenshot of the running asc-for-mac game, stored in `doc/images/`, referenced with a relative link and with an alternative text; every image file there is smaller than 1 MB.
- [x] `README.md` still contains the requirements, the link to the Releases page, the install and start instructions and the licence.
- [x] Every relative link in `README.md` points to an existing file (checked e.g. with a short script or by inspection).
- [x] The user has reviewed the new `README.md` with the screenshots and confirmed it.

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-09T13:53+0100 | open   | Task created  |
| 2026-12-09T16:04+0100 | in-work | Implementation started |
| 2026-12-09T16:57+0100 | done | All acceptance criteria and the Definition of Done are fulfilled; the user confirmed the README |
