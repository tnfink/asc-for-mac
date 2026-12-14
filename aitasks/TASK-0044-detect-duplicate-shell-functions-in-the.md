# TASK-0044: Detect duplicate shell functions in the scripts

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0044 |
| **Short description** | Detect duplicate shell functions in the scripts |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | none |

## Motivation

In TASK-0025, the function `test_licenses_script` was pasted a second time into
`scripts/test.sh`, into the middle of the section of the `tasks.sh` tests, whose header it split.
Bash silently uses the last definition of a function, so the tests still passed and the
duplicate went unnoticed until TASK-0040. A check of the scripts finds such mistakes for every
push (review of the AI specs, 2026-12-14).

## Task description

1. Extend QA-2 in `scripts/check-consistency.sh` ("Syntax and permissions of the scripts"): for
   every `scripts/*.sh`, report each shell function that is defined more than once in the same
   file (e.g. `name() {` or `function name {`), as `duplicate function NAME: scripts/FILE.sh`.
2. Describe the new check in the header comment of `scripts/check-consistency.sh` (its `help`)
   and in the row QA-2 of the table in `skills/perform-qa-measurements/SKILL.md`.
3. Add tests to `scripts/test.sh`: a script with a function defined twice fails QA-2 with the
   message above; the repository passes.

Out of scope: duplicates across different scripts (separate scripts may define functions with
the same name, e.g. `usage`).

## Acceptance criteria

- [ ] `scripts/check-consistency.sh` reports a function defined twice in a script under QA-2 and fails, with the message `duplicate function NAME: scripts/FILE.sh`.
- [ ] `scripts/test.sh` contains tests for this check and passes.
- [ ] `scripts/check-consistency.sh` passes on the repository (no duplicate functions in `scripts/`).
- [ ] `scripts/check-consistency.sh help` and the row QA-2 in `skills/perform-qa-measurements/SKILL.md` describe the check.

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T11:24+0100 | open   | Task created  |
