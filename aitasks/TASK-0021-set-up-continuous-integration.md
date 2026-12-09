# TASK-0021: Set up continuous integration

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0021 |
| **Short description** | Set up continuous integration |
| **Status**        | done <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0007, TASK-0016, TASK-0018, TASK-0020 |

## Motivation

Decided in TASK-0007 (see `doc/qameasures.md`, measure *CI*): build, automated tests and static
checks should run automatically for every push, so that all QA measures actually run. The user
decided that this is done by a continuous integration (CI) instead of a local git hook (S4).

## Task description

Decisions (user, review of this task on 2026-12-09):

- **CI service:** GitHub Actions in the public repository <https://github.com/tnfink/asc-for-mac>,
  on the GitHub-hosted runner with the label `xcode-27` (macOS 27 on Apple Silicon with
  Xcode 27, generally available since 2026-10-15, so it is a stable release in the sense of
  `AGENTS.md`). Before starting, check in the workflow run log that the runner reports macOS 27,
  arm64 and Xcode 27 (`sw_vers`, `uname -m`, `xcodebuild -version`); if the label is no longer
  available or offers other versions, set the status to `waiting` and ask the user.
- **Measures run on every push** (all branches): `scripts/build.sh`, `scripts/test-app.sh`,
  `scripts/check.sh` (including the SBOM check), `scripts/test.sh`, the sanitizer run
  `scripts/test-sanitizers.sh` (S2) and the coverage run `scripts/test-coverage.sh` (S7).
- **Not run on CI:** the UI test `scripts/test-ui.sh` (S6, takes over mouse and keyboard), the
  long-game test `scripts/test-long-game.sh` (S3, only for every release), and everything for
  releases (`scripts/create-dmg.sh`, signing, notarization, `scripts/create-source-archive.sh`).
- **Performance smoke test (S5) on CI:** its time limits were measured on an M2 Max and do not
  fit the runners, so they are not checked on CI (user decision: skip it on CI; narrowed to the time limits
  for the coverage check, see below).
- **Coverage check on CI** (user request, 2026-12-09): `scripts/test-coverage.sh` must also work
  on CI and check against the same `scripts/coverage-baseline.txt` as locally, without
  tolerance. Therefore the code the tests execute must be the same on CI as locally: on CI,
  the performance smoke test still loads the maps and runs the AI turns, and only the check of
  the time limits is skipped (the measured times are still printed).

Steps:

1. Create the workflow `.github/workflows/ci.yml`. It only calls the scripts in `scripts/`, so
   the same commands work locally and on CI; the scripts stay usable with the tools in
   `doc/developerInfrastructure.md`.
2. Install what the runner lacks in the workflow, e.g. clang-tidy from Homebrew's `llvm`
   package, which `scripts/check.sh` needs (see `doc/developerInfrastructure.md`).
3. Skip the check of the time limits of the performance smoke test on CI, and only there: e.g.
   an environment variable that the workflow sets (passed to the tests as `TEST_RUNNER_…`, like
   `ASC_LONG_GAME` in `scripts/test-long-game.sh`) and that
   `app/ASCforMacTests/PerformanceTests.swift` reads before checking the limits. The test
   itself (loading the maps, the AI turns, the other tests in that file) runs unchanged, so the
   coverage is the same as locally. Locally, the limits are still checked.
4. Make the coverage check pass on CI with the committed `scripts/coverage-baseline.txt`. If
   the coverage measured on CI differs from the local one (e.g. because of a different
   environment of the runner, a code path that depends on it, or a different llvm-cov), find
   and remove the cause so that local and CI measurements are identical. Do not lower the
   baseline, add a tolerance or a separate CI baseline for this, and do not run
   `--update-baseline` on CI; if the cause cannot be removed, set the status to `waiting` and
   ask the user.
5. Cache vcpkg's binary cache (`~/.cache/vcpkg/archives`, see
   `doc/developerInfrastructure.md`) between runs, e.g. with `actions/cache`, keyed by
   `vcpkg.json` and `cmake/triplets/`, so the libraries are not rebuilt every time.
6. Push and check that a run on the current state succeeds; fix the cause of failures (in the
   project, not by weakening a check, unless the user decides so).
7. Document the CI in `doc/buildAndTest.md` (what runs, where, the skipped measures, the
   cache, where to see the results) and update `doc/qameasures.md` (measure CI: implemented,
   S5: time limits not checked on CI, S7: also checked on CI with the same baseline).

Out of scope: running the UI test, the long-game test or the release steps on CI; required
status checks or branch protection on GitHub; CI for pull requests from forks beyond what
`on: push` gives.

## Acceptance criteria

- [x] `.github/workflows/ci.yml` exists, is triggered `on: push`, and runs on the GitHub-hosted runner `xcode-27`; the log of a run shows macOS 27, arm64 and Xcode 27.
- [x] The workflow runs `scripts/build.sh`, `scripts/test-app.sh`, `scripts/check.sh`, `scripts/test.sh`, `scripts/test-sanitizers.sh` and `scripts/test-coverage.sh`, and neither `scripts/test-ui.sh` (S6), `scripts/test-long-game.sh` (S3) nor any release step.
- [x] On CI, the performance smoke test runs but does not check its time limits (visible in the test log); locally, `scripts/test-app.sh` still checks them.
- [x] On CI, `scripts/test-coverage.sh` succeeds against the committed `scripts/coverage-baseline.txt`, and the coverage it prints per file and in total is identical to a local run of the same commit; the baseline file and the script's comparison (no tolerance) are unchanged by this task, unless the user decided otherwise.
- [x] A workflow run on the pushed state of this task succeeds (`gh run list --workflow ci.yml` shows `success`).
- [x] vcpkg's binary cache is reused between runs: the log of a second run shows a cache hit and vcpkg restoring the libraries instead of building them.
- [x] `doc/buildAndTest.md` describes the CI, and `doc/qameasures.md` marks the measure CI as implemented, notes that S5's time limits are not checked on CI, and that S7 is also checked on CI with the same baseline.

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-11-19T17:12+0100 | open   | Task created  |
| 2026-12-09T13:29+0100 | in-work | Implementation started |
| 2026-12-09T15:51+0100 | done | All acceptance criteria and the Definition of Done are fulfilled; CI runs 48319500591 and 48324874097 succeeded |
