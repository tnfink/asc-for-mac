// AscFacade.h - The interface between the Swift app and the ASC core.
//
// The Swift app calls only the functions declared here, never ASC's classes directly
// (see doc/architecture.md, section "Structure of the application"). Keep this header free
// of ASC headers and of C++ features that Swift/C++ interoperability does not support.

#ifndef ASCFACADE_ASCFACADE_H
#define ASCFACADE_ASCFACADE_H

#include <string>

namespace ascfacade {

/// Returns the version of the ASC core, e.g. "2.6.99.0" (the version the game writes into save games).
std::string ascVersion();

/// The paths the game needs.
struct GamePaths {
    /// The path of the app's executable.
    std::string executablePath;
    /// The directory with the game data (main.ascdat, asc2_dlg.zip, pbp.ascdat), read only.
    std::string resourceDirectory;
    /// The existing directory for user data: ASC's configuration file asc2rc, save games,
    /// maps and log files.
    std::string userDataDirectory;
};

/// Runs the game: shows ASC's main menu in an SDL window and returns when the player quits,
/// with ASC's exit code (0 = normal end). Blocks the calling thread, which must be the main
/// thread; SDL processes the app's events (including the menu bar) meanwhile.
int runGame(const GamePaths& paths);

/// Asks the running game to quit through ASC's normal quit handling (SDL quit event).
/// Does nothing if the game is not running.
void requestQuit();

// The Mac menu (TASK-0036): it replaces ASC's menu bar and triggers ASC's user actions. An
// action is named like ASC's enum tuseractions (thirdparty/asc/source/sg.h), e.g.
// "ua_savegame". All functions are called on the main thread.

/// Whether `name` is one of the user actions of ASC's menu bar that the Mac menu may trigger.
/// ASC's "Quit" ("ua_exitgame") is not one of them; the app's Quit replaces it.
bool isKnownUserAction(const std::string& name);

/// Whether the user action can be used now: the game runs, a game is loaded, ASC waits for
/// input in its main event loop (no dialog open, nothing else running, menu not locked) and,
/// for "ua_undo" and "ua_redo", there is a step to undo or redo. False for unknown names and
/// while the game does not run.
bool isUserActionAvailable(const std::string& name);

/// Queues the user action; ASC executes it in its main event loop as soon as it is idle, like
/// a click in ASC's own menu, if it is still available then (see isUserActionAvailable).
/// Returns false (and queues nothing) if the action is unknown or the game does not run or has
/// no game loaded. It does not require that ASC was idle just now: while a Mac menu is open,
/// ASC's main loop does not run.
bool requestUserAction(const std::string& name);

// Using the ASC core without a window, e.g. for automated tests (performance smoke test,
// TASK-0018; AI-only long games with saving and loading, TASK-0017; meant to be reused for
// loading maps and save games, TASK-0015). Not to be combined with runGame in the same process.

/// Information about the game loaded with loadMap or loadGame.
struct MapInfo {
    /// Empty if the map was loaded, otherwise why loading failed.
    std::string error;
    /// The size of the map in fields.
    int width = 0;
    int height = 0;
    /// The number of players on the map.
    int playerCount = 0;
};

/// Prepares the ASC core for use without a window: writes ASC's configuration file into the
/// user data directory (like runGame) and reads the game data. Returns an empty string on
/// success, otherwise the error. Only the first call per process does the work.
std::string prepareCoreWithoutWindow(const GamePaths& paths);

/// Loads a map from ASC's search paths (e.g. "asc001.map" from the game data) as the current
/// game, replacing the previous one. Needs prepareCoreWithoutWindow.
MapInfo loadMap(const std::string& fileName);

/// Runs one AI turn: ASC's AI plays the turn of the current player of the current game;
/// afterwards the next player is the current player. Returns an empty string on success,
/// otherwise the error.
std::string runAITurn();

/// Saves the current game as a save game (as the game's "save game"), e.g. "test.sav"; a
/// relative file name is written into the user data directory. Returns an empty string on
/// success, otherwise the error.
std::string saveGame(const std::string& fileName);

/// Loads a save game from ASC's search paths as the current game, replacing the previous
/// one; the game continues with the player whose turn it was when it was saved. Needs
/// prepareCoreWithoutWindow.
MapInfo loadGame(const std::string& fileName);

/// The turn (round) of the current game, counted from 1 by ASC; 0 if no game is loaded.
int currentTurn();

/// The number of players still in the current game; 0 if no game is loaded. ASC's check for
/// the end of a game (checkforvictory) needs a window, so without one a game has ended when
/// fewer than two players are left.
int currentPlayerCount();

/// The position of the player whose turn it is in the current game; -1 if no game is loaded.
int currentPlayer();

}  // namespace ascfacade

#endif  // ASCFACADE_ASCFACADE_H
