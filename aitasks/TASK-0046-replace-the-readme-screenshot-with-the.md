# TASK-0046: Replace the README screenshot with the new app menu

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0046 |
| **Short description** | Replace the README screenshot with the new app menu |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0037 |

## Motivation

The main screenshot of `README.md` (`doc/images/start-map.jpg`, created in TASK-0034) shows the
game in full screen with the open *Game* menu. Its app menu still reads "ASCforMac"; since
TASK-0037 the app menu shows "ASC for Mac". Visitors of the repository see the old name, which
looks like a mistake (found in the review of TASK-0037 and the documentation review on
2026-12-14).

## Task description

1. Take a new screenshot that shows the same as the current one: the start map in full screen
   with the open *Game* menu in the Mac menu bar, the overview map and the unit information, now
   with "ASC for Mac" as the title of the app menu. Use the same size (1920 x 1080 pixels, JPEG)
   and keep the file name `doc/images/start-map.jpg`, so that `README.md` needs no change.
2. Check the alternative text of the image in `README.md` (line 6) and adapt it if the content
   of the picture changed.
3. Screenshots may only be taken of the running game (the user's permission for this project);
   keep intermediate files in the session scratchpad.

Out of scope: the second screenshot `doc/images/battle.png` (it shows no menu bar) and other
changes to the README.

## Acceptance criteria

- [ ] `doc/images/start-map.jpg` shows "ASC for Mac" as the title of the app menu, the open *Game* menu, the overview map and the unit information, at 1920 x 1080 pixels (checked by viewing the image and with `sips -g pixelWidth -g pixelHeight`).
- [ ] `README.md` shows the new image (path unchanged), and its alternative text matches the picture.

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T11:43+0100 | open   | Task created  |
