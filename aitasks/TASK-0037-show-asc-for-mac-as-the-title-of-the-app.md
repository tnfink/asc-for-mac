# TASK-0037: Show ASC for Mac as the title of the app menu

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0037 |
| **Short description** | Show ASC for Mac as the title of the app menu |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | none |

## Motivation

The title in the app menu (the bold first menu in the Mac menu bar, next to the Apple menu)
reads "ASCforMac" instead of the app's name "ASC for Mac". This was noticed in TASK-0036 on the
screenshots of the running game (e.g. `doc/images/start-map.jpg`). The title in the app menu is
to be replaced, so that the menu bar shows the app's real name like every other Mac app.

## Task description

Replace the title in the app menu: it shows "ASC for Mac" instead of "ASCforMac".

- **Cause (found in TASK-0036):** macOS shows the bundle name (`CFBundleName`) as the title of
  the app menu. Xcode generates `Info.plist` (`GENERATE_INFOPLIST_FILE = YES` in
  `ASCforMac.xcodeproj`); `CFBundleName` comes from `PRODUCT_NAME = ASCforMac`, while
  `CFBundleDisplayName` is already "ASC for Mac" (`INFOPLIST_KEY_CFBundleDisplayName`). The menu
  itself is built in `app/ASCforMac/MainMenu.swift` with the title `AppInfo.name`
  ("ASC for Mac"), which macOS does not use for the menu bar.
- Check which other places depend on the product name or bundle name before changing it, e.g.
  the name of the `.app` bundle and the executable (`ASCforMac.app`), the scripts in `scripts/`
  (`run.sh`, `create-dmg.sh`, the test scripts), the CI workflow, the UI test and
  `doc/buildAndTest.md`. If the fix would rename the app bundle or the executable, ask the user
  first.
- **Out of scope:** other names of the app (e.g. the `.dmg` file name or the window title of
  the game).

## Acceptance criteria

- [ ] The title of the app menu in the Mac menu bar is "ASC for Mac", in the Debug and in the
      Release build (checked with the running app, e.g. in the UI test or by inspection).
- [ ] `CFBundleName` in `Contents/Info.plist` of the built app is "ASC for Mac", or the
      documentation explains how the title is set otherwise.
- [ ] The UI test checks the title of the app menu.
- [ ] All scripts, tests and the CI still work with the change (`scripts/test-app.sh`,
      `scripts/test-ui.sh`, `scripts/test.sh`, `scripts/check.sh` pass).

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-11T16:21+0100 | open   | Task created  |
