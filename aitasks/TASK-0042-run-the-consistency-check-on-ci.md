# TASK-0042: Run the consistency check on CI

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0042 |
| **Short description** | Run the consistency check on CI |
| **Status**        | done <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0040 |

## Motivation

TASK-0040 added `scripts/check-consistency.sh` (QA-2 to QA-6 of the skill
`perform-qa-measurements`: syntax and permissions of the scripts, readable task files, valid
task dependencies, well-formed and registered skills, valid links in Markdown files). So far it
only runs when someone calls it or the skill. The CI is to run it as well (user), so that
broken links, a skill missing in `AGENTS.md` or a task with an unknown dependency are found
for every push, like the other checks. The script needs only Bash and Python 3 and takes
a few seconds.

## Task description

1. Add a step to the CI workflow `.github/workflows/ci.yml` that runs
   `scripts/check-consistency.sh`, after the step "Tests of the scripts" and with
   `if: ${{ !cancelled() }}`, like the other checks, so that it also runs after a failed step.
2. Update the description of the CI in `doc/buildAndTest.md`, section *Continuous
   integration* (the list of scripts the workflow calls), and the header comment of
   `.github/workflows/ci.yml` if it lists the checks.
3. Update the description of the QA measure CI in `doc/qameasures.md` if it lists the checks
   the CI runs, and the row QA-13 in `skills/perform-qa-measurements/SKILL.md` only if it
   names the checks.

Out of scope: changes to `scripts/check-consistency.sh` itself and other changes to the CI.

## Acceptance criteria

- [x] `.github/workflows/ci.yml` has a step that runs `scripts/check-consistency.sh` with `if: ${{ !cancelled() }}`.
- [x] The CI run for the pushed commit succeeds, and its log shows the output of `scripts/check-consistency.sh` with five lines starting with `OK` (`gh run view <id> --log`). Run 49252083346 for `75f717fbc`: success, five `OK` lines.
- [x] `doc/buildAndTest.md`, section *Continuous integration*, names `scripts/check-consistency.sh` among the scripts the CI calls.

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T10:07+0100 | open   | Task created  |
| 2026-12-14T10:13+0100 | in-work | Implementation started |
| 2026-12-14T10:39+0100 | done | All acceptance criteria and the Definition of Done are fulfilled |
