# TASK-0044: Detect duplicate shell functions in the scripts

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0044 |
| **Short description** | Detect duplicate shell functions in the scripts |
| **Status**        | done <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0040 |

## Motivation

In TASK-0025, the function `test_licenses_script` was pasted a second time into
`scripts/test.sh`, into the middle of the section of the `tasks.sh` tests, whose header it split.
Bash silently uses the last definition of a function, so the tests still passed and the
duplicate went unnoticed until TASK-0040. A check of the scripts finds such mistakes for every
push (review of the AI specs, 2026-12-14).

## Task description

1. Extend QA-2 (function `check_scripts` in `scripts/check-consistency.sh`, "Syntax and
   permissions of the scripts"): for every `scripts/*.sh`, report each shell function that is
   defined more than once in the same file, as `duplicate function NAME: scripts/FILE.sh`.
   - Count the Bash forms of a definition at the start of a line (indentation allowed):
     `name() {`, `name () {`, `function name {` and `function name() {`.
   - Do not count functions of embedded programs with parameters, e.g. the awk function
     `function replace(line, placeholder, value, …) {` in `scripts/tasks.sh`.
   - The check works line by line and does not tell heredocs apart; name this limitation in
     the help text. No script in `scripts/` defines functions in a heredoc (checked on
     2026-12-14).
2. Describe the new check in the header comment of `scripts/check-consistency.sh` (its `help`)
   and in the row QA-2 of the table in `skills/perform-qa-measurements/SKILL.md`.
3. Add tests to `test_check` in `scripts/test.sh` (repositories made with `make_check_repo`): a
   script with a function defined twice fails QA-2 with the message above; a script with
   different functions, and one with an awk function with parameters, passes.

Out of scope: duplicates across different scripts (separate scripts may define functions with
the same name, e.g. `usage`).

## Acceptance criteria

- [x] `scripts/check-consistency.sh` reports a function defined twice in a script under QA-2 and fails, with the message `duplicate function NAME: scripts/FILE.sh`.
- [x] `scripts/test.sh` contains tests for this check (a duplicate fails, different functions and an awk function with parameters pass) and passes.
- [x] `scripts/check-consistency.sh` passes on the repository (no duplicate functions in `scripts/`).
- [x] `scripts/check-consistency.sh help` and the row QA-2 in `skills/perform-qa-measurements/SKILL.md` describe the check.

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T11:24+0100 | open   | Task created  |
| 2026-12-14T12:01+0100 | in-work | Implementation started |
| 2026-12-14T12:02+0100 | done | All acceptance criteria and the Definition of Done are fulfilled |
