# TASK-0045: Update the help texts of test-app.sh and test-ui.sh

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0045 |
| **Short description** | Update the help texts of test-app.sh and test-ui.sh |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | none |

## Motivation

The help texts (header comments, printed by `--help`) of two test scripts describe less than the
scripts do (found in the documentation review on 2026-12-14): `scripts/test-app.sh` says it runs
"the Swift Testing tests of the facade and the test that runs ASC's unittester", but it runs all
suites of `ASCforMacTests` (e.g. `AppTests`, `AscMenusTests`, `LicenseInfoTests`,
`PerformanceTests`); `scripts/test-ui.sh` mentions only "the menu bar, the About window and Quit",
but the UI test also checks the Licenses window, the View menu, the menus with ASC's actions and
the agreement of the first start. Developers and the AI read these texts to decide which script
to run.

## Task description

1. Update the header comment of `scripts/test-app.sh`: it runs all tests of the scheme
   `ASCforMac` (the Swift Testing suites in `app/ASCforMacTests/`, including the test that runs
   ASC's `unittester` and the performance smoke test), not the UI test and not the long-game test.
2. Update the header comment of `scripts/test-ui.sh` with what the UI test checks, in line with
   `doc/buildAndTest.md`, section *UI test* (app menu title, About, Licenses, View menu, ASC's
   menus and their dimmed items, the agreement of the first start, Cmd+Q).
3. Keep the texts short and refer to `doc/buildAndTest.md` for the details.

Out of scope: changes to what the scripts do.

## Acceptance criteria

- [ ] `scripts/test-app.sh --help` names all suites it runs or says that it runs all tests of the scheme `ASCforMac` (without the UI test and the long-game test), with a reference to `doc/buildAndTest.md`.
- [ ] `scripts/test-ui.sh --help` names the checks listed in `doc/buildAndTest.md`, section *UI test*, or summarizes them and refers to that section.
- [ ] `scripts/test.sh` passes (its tests check that `--help` of each script shows the usage).

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T11:43+0100 | open   | Task created  |
