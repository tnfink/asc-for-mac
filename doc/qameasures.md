# QA Measures

This document describes the automated quality assurance (QA) measures of **asc-for-mac**,
derived from the quality objectives in `doc/qualityobjectives.md` (ISO/IEC 25010:2023, rating
1 = least important to 5 = most important). The measures were decided by the project owner in
TASK-0007. A rationale marked *"proposed by the AI, accepted by the user"* consists of the
arguments of the AI's suggestion, which the user accepted as the reason.

How to run the existing measures is described in `doc/buildAndTest.md`.

## Existing QA measures (from TASK-0006)

| Measure | What it checks | Quality objectives |
|---------|----------------|--------------------|
| Facade tests (Swift Testing, `scripts/test-app.sh`) | The facade returns correct results from the ASC core | Functional suitability (3) |
| ASC's `unittester` (run by the Swift tests and `scripts/test-core.sh`) | About 19 test modules of the game core: attack, movement, research, AI, events, stream encoding (save game format), map loading | Functional suitability (3), Compatibility (4), Reliability (4) |
| `swift format lint` (`scripts/check.sh`) | Uniform formatting of the Swift code | Maintainability (2) |
| SwiftLint, strict (Xcode build) | Risky Swift patterns, e.g. force casts | Reliability (4), Maintainability (2) |
| clang-tidy (facade, `scripts/check.sh`) | Bug-prone patterns, CERT rules, modernization | Reliability (4), Security (2), Maintainability (2) |
| Clang Static Analyzer (facade, `scripts/check.sh`) | Null pointers, memory and logic errors | Reliability (4), Security (2) |
| Compiler warnings as errors (Swift app, facade) | All warnings, including the use of deprecated APIs in the project's own code | Reliability (4), Flexibility (2) |

**Gaps** identified in TASK-0007:

- **Compatibility (4):** no test uses real maps and save games from ASC on other systems.
- **Reliability (4):** the old C++ core runs with a new compiler on arm64 for the first time,
  without a check for memory errors at runtime; a crash after a long game is not tested.
- The static checks cover only the project's own code, not the ASC core.
- The measures do not run automatically.

## Decided QA measures

| # | Measure | Quality objectives | When it runs | Task |
|---|---------|--------------------|--------------|------|
| S1 | **Compatibility test with real files:** a set of maps and save games created with ASC on Linux (and Windows, if available) is loaded automatically; save games are also saved again and compared. | Compatibility (4) | With the automated tests | TASK-0015 |
| S2 | **Sanitizer run:** `unittester` and the Swift tests also run with AddressSanitizer and UndefinedBehaviorSanitizer (`scripts/test-sanitizers.sh`, implemented). | Reliability (4) | Active immediately, with the automated tests | TASK-0016 |
| S3 | **Long-game test:** an automated game AI against AI over many turns on standard maps, without a window; it must not crash, and saving and loading in between must work (`scripts/test-long-game.sh`, implemented; maps and settings below). | Reliability (4), Compatibility (4) | For every release (not at the end of each task: it takes about 2¼ minutes, user decision) | TASK-0017 |
| S5 | **Performance smoke test:** time limits for loading a map and for an AI turn (`PerformanceTests` in `scripts/test-app.sh`, implemented; maps and limits below; on CI the time limits are not checked). | Performance efficiency (3) | With the automated tests, for regression testing | TASK-0018 |
| S6 | **UI test** (XCTest UI testing): starts the app and checks the menu bar (including the View menu and the menus with ASC's actions, TASK-0036), About, Licenses, the agreement of the first start (Show Licence, Decline, closing, Accept) and Quit (`scripts/test-ui.sh`, implemented; the app is started without the game). | Interaction capability (3) | With its own command, since it takes over mouse and keyboard (user decision in TASK-0019) | TASK-0019 |
| S7 | **Code coverage** of the Swift app and the facade, measured with Xcode's coverage data, so that regressions in coverage are detected (`scripts/test-coverage.sh`, implemented; baseline in `scripts/coverage-baseline.txt`, at first 61.34 %, 73 of 119 lines; also checked on CI with the same baseline). | Maintainability (2), Functional suitability (3) | Active immediately, with the automated tests | TASK-0020 |
| CI | **Continuous integration:** build, automated tests and static checks run automatically for every push (instead of S4) (GitHub Actions, `.github/workflows/ci.yml`, implemented; see `doc/buildAndTest.md`, *Continuous integration*). | All objectives (ensures that the measures actually run) | For every push | TASK-0021 |

**Security of network play (S8)** is decided together with the handling of network games in
TASK-0009, which records the resulting QA measures in this document.

### Rationale

- **S1** — *proposed by the AI, accepted by the user:* Compatibility is the highest-rated
  objective (together with Reliability); maps and save games from other systems must work, and
  only real files from those systems show whether they do. The test needs the playable game from
  TASK-0013 and adds the facade functions for loading and saving.
- **S2** — *proposed by the AI, accepted by the user:* the C++ core runs with a new compiler
  on arm64 for the first time; sanitizers find memory errors and undefined behavior at runtime,
  like the alignment problem found in TASK-0012, before they cause crashes (Reliability). The
  user decided that it must be active immediately. The first run (TASK-0016) found no memory
  errors and three cases of undefined behavior in the ASC core; the user decided to fix two of
  them in `thirdparty/asc/`, to compile the core with `-fwrapv` for the third (signed overflow
  the AI relies on), and to offer the fixes to ASC as a pull request (TASK-0022:
  <https://github.com/ValHaris/asc-hq/pull/8>, merged on 2026-12-11; since TASK-0039 the fixes
  are part of ASC in the subtree). See
  `doc/thirdparty.md`. With Xcode 27.2 (TASK-0021), the sanitizer run found a further case in
  `source/libs/triangul/monotone.c`; the user decided to fix it in `thirdparty/asc/` as well.
- **S3** — *proposed by the AI, accepted by the user:* the user named a crash after a long game
  as a bad user experience (Reliability); only a long automated game tests this, including
  saving and loading in between. The user decided that it runs at least for every release and,
  if it is fast, at the end of each task. In TASK-0017 the user decided that, at about 2¼
  minutes, it runs only for every release.
- **S5** (user): important for regression testing; the user wants that the user does not have
  to wait (Performance efficiency).
- **S6** — *proposed by the AI, accepted by the user:* the app should behave like a native Mac
  app (Interaction capability); a UI test checks the menu bar, About and Quit automatically. The
  user decided that it is done in its own task.
- **S7** (user): it makes sense to measure the coverage early to detect regressions; there is no
  benefit in adding it later. (The AI had suggested not to add it now because of its low value
  at this stage.) In TASK-0020 the user decided to build the coverage run separately from the
  normal build, to compare the total and each file's line coverage with the baseline without
  tolerance, and to update the baseline with an option of the command.
- **CI** (user): an automatic run for every push is done by a CI later, instead of a local git
  hook (S4). In the review of TASK-0021 the user decided: GitHub Actions on the hosted runner
  `xcode-27`; on every push the build, the automated tests, the static check, the script
  tests, the sanitizer run (S2) and the coverage run (S7) (since TASK-0042 also the consistency
  check `scripts/check-consistency.sh`), not the UI test (S6), the long-game
  test (S3) or the release steps; the performance smoke test (S5) runs without checking its
  time limits, so that the coverage check works on CI with the same baseline.

### Performance smoke test (S5): maps and time limits

Agreed with the user in TASK-0018. The test (`app/ASCforMacTests/PerformanceTests.swift`)
loads each standard map through the facade without a window and lets ASC's AI play one round
(every player's turn once, `ascfacade::runAITurn`); it fails if the load time or the average
AI turn exceeds the limit. The AI runs as in the game, i.e. not in its benchmark mode (in the
game, each tactics search of the AI is limited to 10 s, `config.maxTactTime`).

| Map | Size (fields) | Players | Measured: load | Measured: average AI turn | Limit: load | Limit: average AI turn |
|-----|---------------|---------|----------------|---------------------------|-------------|------------------------|
| `asc001.map` (startup map, small) | 9 × 22 | 2 | 0.001–0.003 s | 0.005 s | 0.1 s | 0.1 s |
| `railstations2.map` (medium, busy AI) | 27 × 54 | 4 | 0.006 s | 0.74–0.78 s | 0.1 s | 2.5 s |
| `asc014.map` (largest campaign map) | 51 × 106 | 3 | 0.009–0.010 s | 1.28–1.31 s | 0.1 s | 4 s |

- **Measured on:** Apple M2 Max (Mac14,5, 12 cores, 32 GB), Debug build (the configuration of
  `scripts/test-app.sh`), 5 runs; the times varied by less than 5 % (ASC's AI is
  deterministic). The slowest single AI turn was 2.03 s (asc014).
- **Limits:** about three times the measured values (user decision), so the test catches clear
  regressions and stays stable on a slower or busy Mac. Other machines may need other limits;
  on CI (TASK-0021) the limits are not checked (user decision), only the times are printed.
- **Selection of the maps** (user decision): small, medium and large, from a survey of 16 maps
  shipped with ASC; all maps loaded in under 0.02 s, and the AI turns took up to about 2 s.

### Long-game test (S3): maps and settings

Agreed with the user in TASK-0017. The test (`app/ASCforMacTests/LongGameTests.swift`, run by
`scripts/test-long-game.sh`) lets ASC's AI play all players through the facade without a
window and fails on a crash, an error reported by ASC or a failed save or load.

- **Maps:** the standard maps of the performance smoke test (S5): `asc001.map`,
  `railstations2.map` and `asc014.map`.
- **Rounds:** 100 per map (a round is every player's turn once).
- **Saving and loading:** after every 10 rounds; after loading, the turn, the current player
  and the number of players must be unchanged.
- **Early end:** a game that ends before 100 rounds passes and the test reports the round.
  Without a window, a game has ended when fewer than two players are left, because ASC's own
  check (`checkforvictory`) needs dialogs.
- **Frequency:** for every release; not at the end of each task (user decision).

First run (Apple M2 Max, Debug build): passed in about 2 minutes (2¼ minutes for the script
with the app already built).

| Map | Players | Result after 100 rounds | Duration |
|-----|---------|-------------------------|----------|
| `asc001.map` | 2 | 2 players left | 0.1 s |
| `railstations2.map` | 4 | 4 players left | 40 s |
| `asc014.map` | 3 | 2 players left (one eliminated in round 12 of a trial run) | 77 s |

## Suggested measures that were not chosen

| # | Measure | Reason |
|---|---------|--------|
| S4 | A git `pre-push` hook running `scripts/check.sh` and `scripts/test-app.sh` before each push. | (user) This will be done by the CI later (TASK-0021). |
| S8 | Security test of network play (open ports, malformed packets) as a separate measure. | (user) Belongs to TASK-0009, which decides the handling of network games and how network play is secured and tested. |
