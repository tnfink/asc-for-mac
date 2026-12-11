// AscCoreAdapter.cpp - Calls into the ASC core. Compiled with C++11 (see AscCoreAdapter.h).

#include "AscCoreAdapter.h"

#include <SDL.h>

#include <map>
#include <memory>
#include <vector>

#include "ai/ai.h"
#include "applicationstarter.h"
#include "asc-mainscreen.h"
#include "autotraining.h"
#include "basestrm.h"
#include "dlg_box.h"
#include "gamemap.h"
#include "gameoptions.h"
#include "loaders.h"
#include "pgfilearchive.h"
#include "researchexecution.h"
#include "resourcenet.h"
#include "sdl/sound.h"
#include "sg.h"
#include "sgstream.h"
#include "spfst-legacy.h"
#include "strtmesg.h"
#include "tasks/taskcontainer.h"
#include "turncontrol.h"
#include "viewcalculation.h"

// ASC's main program (thirdparty/asc/source/sg.cpp), renamed by a compile definition in
// core/CMakeLists.txt.
int asc_game_main(int argc, char** argv);

// Runs ASC's AI for the current player (thirdparty/asc/source/turncontrol.cpp, not declared
// in a header); the game calls it for every computer player.
void runai(GameMap* actmap, int playerView, MapDisplayInterface* display);

namespace ascadapter {

namespace {

std::string withTrailingSlash(const std::string& path) {
    if (!path.empty() && path.back() != '/') {
        return path + "/";
    }
    return path;
}

// Writes ASC's configuration file in the user data directory, with the search paths ASC
// reads and writes its files from: first the user data directory (save games, maps, log),
// then the game data in the app bundle. The other options of an existing file are kept;
// the search paths are set at every start, because the app bundle may have moved.
void prepareConfiguration(const std::string& configFile, const GamePaths& paths) {
    CGameOptions* options = CGameOptions::Instance();
    if (exist(configFile)) {
        options->load(configFile);
    }
    options->searchPathNum = 0;
    options->addSearchPath(withTrailingSlash(paths.userDataDirectory));
    options->addSearchPath(withTrailingSlash(paths.resourceDirectory));
    options->setChanged();
    writegameoptions(configFile);
}

// The state of the ASC core used without a window (prepareCoreWithoutWindow), kept for the
// lifetime of the process.
struct CoreState {
    bool prepared = false;
    std::unique_ptr<GameMap> currentMap;
};

CoreState& coreState() {
    static CoreState state;
    return state;
}

// Runs an action of the ASC core and turns ASC's exceptions into an error message (empty if
// the action succeeded).
template <typename Action>
std::string catchingAscErrors(Action action) {
    try {
        action();
        return {};
    } catch (const ASCmsgException& e) {
        return e.getMessage();
    } catch (const tfileerror& e) {
        return "error accessing file " + e.getFileName();
    } catch (const ActionResult& e) {
        return "action failed: " + e.getMessage();
    } catch (const ShutDownMap&) {
        return "the game ended (no player left to play)";
    } catch (const NoMapLoaded&) {
        return "the game ended (no map loaded)";
    } catch (const ASCexception&) {
        return "error in the ASC core";
    } catch (const std::exception& e) {
        return e.what();
    } catch (...) {
        return "unknown error in the ASC core";
    }
}

void runResearchOfPlayer(Player& player) {
    runResearch(player, nullptr, nullptr);
}

// What happens at the start of a player's turn in a loaded map, as in ASC's unittester
// (deployMapPlayingHooks in unittests/main.cpp) without the replay logging; the game's
// version in sg.cpp also connects its user interface.
void deployMapPlayingHooks(GameMap* map) {
    map->sigPlayerTurnBegins.connect(sigc::ptr_fun(&transfer_all_outstanding_tribute));
    map->sigPlayerTurnBegins.connect(sigc::ptr_fun(&runResearchOfPlayer));
}

int existingPlayers(const GameMap& map) {
    int count = 0;
    for (int i = 0; i < map.getPlayerCount(); ++i) {
        if (map.getPlayer(i).exist()) {
            ++count;
        }
    }
    return count;
}

}  // namespace

namespace {

// The user actions of ASC's menu bar (Menu::setup() in thirdparty/asc/source/asc-mainscreen.cpp)
// that the Mac menu offers, by the names of the enum tuseractions (sg.h). ASC's "Quit"
// (ua_exitgame) is missing: the app's Quit replaces it (see doc/architecture.md).
#define ASCFORMAC_ACTION(action) {#action, action}
const std::map<std::string, tuseractions>& menuActions() {
    static const std::map<std::string, tuseractions> actions = {
    ASCFORMAC_ACTION(ua_gamepreferences),
    ASCFORMAC_ACTION(ua_soundDialog),
    ASCFORMAC_ACTION(ua_emailOptions),
    ASCFORMAC_ACTION(ua_mainmenu),
    ASCFORMAC_ACTION(ua_newGame),
    ASCFORMAC_ACTION(ua_loadgame),
    ASCFORMAC_ACTION(ua_loadrecentgame),
    ASCFORMAC_ACTION(ua_savegame),
    ASCFORMAC_ACTION(ua_continuenetworkgame),
    ASCFORMAC_ACTION(ua_continuerecentnetworkgame),
    ASCFORMAC_ACTION(ua_changepassword),
    ASCFORMAC_ACTION(ua_networksupervisor),
    ASCFORMAC_ACTION(ua_setupalliances),
    ASCFORMAC_ACTION(ua_giveunitaway),
    ASCFORMAC_ACTION(ua_settribute),
    ASCFORMAC_ACTION(ua_chooseTechnology),
    ASCFORMAC_ACTION(ua_cancelResearch),
    ASCFORMAC_ACTION(ua_editPlayerData),
    ASCFORMAC_ACTION(ua_undo),
    ASCFORMAC_ACTION(ua_redo),
    ASCFORMAC_ACTION(ua_actionManager),
    ASCFORMAC_ACTION(ua_taskManager),
    ASCFORMAC_ACTION(ua_runOpenTasks),
    ASCFORMAC_ACTION(ua_writeLuaCommands),
    ASCFORMAC_ACTION(ua_runLuaCommands),
    ASCFORMAC_ACTION(ua_vehicleinfo),
    ASCFORMAC_ACTION(ua_viewunitweaponrange),
    ASCFORMAC_ACTION(ua_viewunitmovementrange),
    ASCFORMAC_ACTION(ua_GameStatus),
    ASCFORMAC_ACTION(ua_UnitSetInfo),
    ASCFORMAC_ACTION(ua_unitGuideDialog),
    ASCFORMAC_ACTION(ua_viewterraininfo),
    ASCFORMAC_ACTION(ua_unitweightinfo),
    ASCFORMAC_ACTION(ua_researchinfo),
    ASCFORMAC_ACTION(ua_showPlayerSpeed),
    ASCFORMAC_ACTION(ua_cargosummary),
    ASCFORMAC_ACTION(ua_unitsummary),
    ASCFORMAC_ACTION(ua_unitproductionanalysis),
    ASCFORMAC_ACTION(ua_showMiningPower),
    ASCFORMAC_ACTION(ua_newmessage),
    ASCFORMAC_ACTION(ua_createReminder),
    ASCFORMAC_ACTION(ua_viewqueuedmessages),
    ASCFORMAC_ACTION(ua_viewsentmessages),
    ASCFORMAC_ACTION(ua_viewreceivedmessages),
    ASCFORMAC_ACTION(ua_viewjournal),
    ASCFORMAC_ACTION(ua_editjournal),
    ASCFORMAC_ACTION(ua_writemaptopcx),
    ASCFORMAC_ACTION(ua_writescreentopcx),
    ASCFORMAC_ACTION(ua_selectgraphicset),
    ASCFORMAC_ACTION(ua_gotoPosition),
    ASCFORMAC_ACTION(ua_changeresourceview),
    ASCFORMAC_ACTION(ua_toggleunitshading),
    ASCFORMAC_ACTION(ua_viewPipeNet),
    ASCFORMAC_ACTION(ua_visibilityInfo),
    ASCFORMAC_ACTION(ua_viewReactionfireOverlay),
    ASCFORMAC_ACTION(ua_viewUnitinfoOverlay),
    ASCFORMAC_ACTION(ua_viewUnitexperienceOverlay),
    ASCFORMAC_ACTION(ua_viewButtonPanel),
    ASCFORMAC_ACTION(ua_viewWindPanel),
    ASCFORMAC_ACTION(ua_viewUnitInfoPanel),
    ASCFORMAC_ACTION(ua_viewOverviewMapPanel),
    ASCFORMAC_ACTION(ua_viewMapControlPanel),
    ASCFORMAC_ACTION(ua_increase_zoom),
    ASCFORMAC_ACTION(ua_decrease_zoom),
    ASCFORMAC_ACTION(ua_reset_zoom),
    ASCFORMAC_ACTION(ua_showsearchdirs),
    ASCFORMAC_ACTION(ua_SDLinfo),
    ASCFORMAC_ACTION(ua_locatefile),
    ASCFORMAC_ACTION(ua_testMessages),
    ASCFORMAC_ACTION(ua_viewfont),
    ASCFORMAC_ACTION(ua_getMemoryFootprint),
    ASCFORMAC_ACTION(ua_eventInfo),
    ASCFORMAC_ACTION(ua_clearImageCache),
    ASCFORMAC_ACTION(ua_reloadDlgTheme),
    ASCFORMAC_ACTION(ua_repaint),
    ASCFORMAC_ACTION(ua_resourceAnalysis),
    ASCFORMAC_ACTION(ua_showTechAdapter),
    ASCFORMAC_ACTION(ua_showUnitEndurance),
    ASCFORMAC_ACTION(ua_GameParameterInfo),
    ASCFORMAC_ACTION(ua_recompteview),
    ASCFORMAC_ACTION(ua_createUnitCostList),
    ASCFORMAC_ACTION(ua_benchgamewov),
    ASCFORMAC_ACTION(ua_benchgamewv),
    ASCFORMAC_ACTION(ua_aibench),
    ASCFORMAC_ACTION(ua_unitAiOptions),
    ASCFORMAC_ACTION(ua_showUsedPackages),
    ASCFORMAC_ACTION(ua_unitMovementInfo),
    ASCFORMAC_ACTION(ua_requireThisGameVersion),
    ASCFORMAC_ACTION(ua_help),
    ASCFORMAC_ACTION(ua_viewlayerhelp),
    ASCFORMAC_ACTION(ua_viewaboutmessage),
    };
    return actions;
}
#undef ASCFORMAC_ACTION

// The state of the Mac menu while the game runs (main thread only: AppKit calls the menu while
// SDL processes the events in one of ASC's event loops).
struct MenuState {
    bool connected = false;
    // Whether the last idle call came from ASC's main event loop (not from a modal dialog),
    // and when it happened (SDL ticks).
    bool lastIdleInMainLoop = false;
    Uint32 lastMainLoopIdleTicks = 0;
    // The action selected in the Mac menu, executed at the next idle call of the main loop.
    bool hasPendingAction = false;
    tuseractions pendingAction = ua_repaint;
};

MenuState& menuState() {
    static MenuState state;
    return state;
}

// How long after the last idle call of the main loop ASC still counts as waiting for input.
// The main loop calls it about every millisecond while it is idle; event loops of ASC that do
// not call it (e.g. while the AI plays or in older dialogs) stop it, so the menu is dimmed then.
const Uint32 maxIdleAgeTicks = 300;

// Whether ASC's main screen waits for input in ASC's main event loop: a game is loaded, no
// dialog is open, ASC does not run anything else and has not locked its menu (e.g. replay).
bool mainLoopWaitsForInput() {
    const MenuState& state = menuState();
    return mainScreenWidget != nullptr && actmap != nullptr && state.lastIdleInMainLoop &&
           SDL_GetTicks() - state.lastMainLoopIdleTicks <= maxIdleAgeTicks &&
           !mainScreenWidget->standardActionsAreLocked();
}

bool isAvailable(tuseractions action) {
    if (!mainLoopWaitsForInput()) {
        return false;
    }
    switch (action) {
        case ua_undo:
            return actmap->actions.canUndo();
        case ua_redo:
            return actmap->actions.canRedo();
        default:
            return true;
    }
}

// Called by ASC whenever ParaGUI is idle (ASC_MainScreenWidget::sigIdle). Executes the action
// selected in the Mac menu in ASC's main event loop, like a click in ASC's own menu.
void onIdle(bool inMainLoop) {
    MenuState& state = menuState();
    state.lastIdleInMainLoop = inMainLoop;
    if (!inMainLoop) {
        return;
    }
    state.lastMainLoopIdleTicks = SDL_GetTicks();
    if (state.hasPendingAction) {
        state.hasPendingAction = false;
        if (isAvailable(state.pendingAction)) {
            executeUserAction(state.pendingAction);
        }
    }
}

void connectMenu() {
    MenuState& state = menuState();
    if (!state.connected) {
        ASC_MainScreenWidget::sigIdle.connect(sigc::ptr_fun(&onIdle));
        state.connected = true;
    }
}

}  // namespace

std::string ascVersion() {
    return getVersionString();
}

bool isKnownUserAction(const std::string& name) {
    return menuActions().count(name) != 0;
}

bool isUserActionAvailable(const std::string& name) {
    const auto entry = menuActions().find(name);
    return entry != menuActions().end() && isAvailable(entry->second);
}

bool requestUserAction(const std::string& name) {
    const auto entry = menuActions().find(name);
    // No check of the time of the last idle call here: while a Mac menu is open, AppKit holds
    // the main thread and ASC's main loop does not run, so the last idle call may be long ago
    // when the player chooses an item. AppKit lets the player choose only items that were
    // available when the menu opened (isUserActionAvailable); onIdle checks again before ASC
    // executes the action.
    if (entry == menuActions().end() || mainScreenWidget == nullptr || actmap == nullptr) {
        return false;
    }
    MenuState& state = menuState();
    state.pendingAction = entry->second;
    state.hasPendingAction = true;
    return true;
}

int runGame(const GamePaths& paths) {
    const std::string configFile = withTrailingSlash(paths.userDataDirectory) + "asc2rc";
    prepareConfiguration(configFile, paths);

    // The same command line as "asc -c <configuration file>".
    std::vector<std::string> arguments = {paths.executablePath, "-c", configFile};
    std::vector<char*> argv;
    argv.reserve(arguments.size() + 1);
    for (std::string& argument : arguments) {
        argv.push_back(&argument.front());
    }
    argv.push_back(nullptr);
    connectMenu();
    return asc_game_main(static_cast<int>(arguments.size()), argv.data());
}

void requestQuit() {
    // ASC quits through its normal quit handling when it receives SDL's quit event.
    if (SDL_WasInit(SDL_INIT_EVENTS) != 0) {
        SDL_Event event;
        SDL_zero(event);
        event.type = SDL_QUIT;
        SDL_PushEvent(&event);
    }
}

std::string prepareCoreWithoutWindow(const GamePaths& paths) {
    CoreState& state = coreState();
    if (state.prepared) {
        return {};
    }
    const std::string configFile = withTrailingSlash(paths.userDataDirectory) + "asc2rc";
    // The same steps as ASC's unittester (thirdparty/asc/source/unittests/main.cpp):
    // configuration and search paths, sound switched off, the hooks of the game (also set by
    // ASC's main program in sg.cpp), ParaGUI's file archive, palette and game data.
    std::string error = catchingAscErrors([&] {
        prepareConfiguration(configFile, paths);
        initFileIO(configFile);
        static const SoundSystem soundSystem(true, true, true);
        tspfldloaders::mapLoaded.connect(sigc::ptr_fun(&deployMapPlayingHooks));
        TaskContainer::registerHooks();
        GameMap::sigPlayerTurnEndsStatic.connect(sigc::ptr_fun(&automaticTrainig));
        static const std::string executablePath = paths.executablePath;
        static const PG_FileArchive archive(executablePath.c_str());
        loadpalette();
        virtualscreenbuf.init();
        loaddata();
    });
    if (error.empty()) {
        state.prepared = true;
    }
    return error;
}

namespace {

// Loads a map or a save game with ASC's loader as the current game, replacing the previous
// one (loadMap, loadGame).
template <typename Loader>
MapInfo loadAsCurrentGame(const std::string& fileName, Loader loader) {
    CoreState& state = coreState();
    MapInfo info = {std::string(), 0, 0, 0};
    if (!state.prepared) {
        info.error = "the ASC core is not prepared (prepareCoreWithoutWindow)";
        return info;
    }
    state.currentMap.reset();
    std::unique_ptr<GameMap> map;
    info.error = catchingAscErrors([&] {
        // Like startMap() of ASC's unittester (unittests/unittestutil.cpp) and loadGameFromFile()
        // in sg.cpp, but without mapLoadingExceptionChecker, which reports errors in a message
        // box: ASC's exceptions are returned as the error. No replay is recorded.
        map.reset(loader(fileName));
        if (!map) {
            return;
        }
        map->levelfinished = 0;
        std::unique_ptr<GameMap::ReplayInfo>(map->replayinfo).reset();
        map->replayinfo = nullptr;
        computeview(map.get());
        if (map->actplayer == -1) {
            try {
                next_turn(map.get(), NextTurnStrategy_Abort(), nullptr, -1);
            } catch (const NoMapLoaded&) {
                // next_turn has deleted the map.
                const GameMap* const deletedByNextTurn = map.release();
                static_cast<void>(deletedByNextTurn);
                throw;
            }
        }
    });
    if (info.error.empty() && !map) {
        info.error = "could not load " + fileName;
    }
    if (!info.error.empty()) {
        return info;
    }
    info.width = map->xsize;
    info.height = map->ysize;
    info.playerCount = existingPlayers(*map);
    state.currentMap = std::move(map);
    return info;
}

GameMap* loadMapFile(const std::string& fileName) {
    return tmaploaders::loadmap(fileName);
}

GameMap* loadSaveGameFile(const std::string& fileName) {
    return tsavegameloaders::loadGameFromFile(fileName);
}

}  // namespace

MapInfo loadMap(const std::string& fileName) {
    return loadAsCurrentGame(fileName, &loadMapFile);
}

std::string saveGame(const std::string& fileName) {
    GameMap* map = coreState().currentMap.get();
    if (map == nullptr) {
        return "no game loaded (loadMap, loadGame)";
    }
    return catchingAscErrors([&] {
        // What savegame() in loaders.cpp does, without its message box on errors.
        tsavegameloaders loader;
        loader.savegame(map, fileName);
    });
}

MapInfo loadGame(const std::string& fileName) {
    return loadAsCurrentGame(fileName, &loadSaveGameFile);
}

int currentTurn() {
    const GameMap* map = coreState().currentMap.get();
    return map == nullptr ? 0 : map->time.turn();
}

int currentPlayerCount() {
    const GameMap* map = coreState().currentMap.get();
    return map == nullptr ? 0 : existingPlayers(*map);
}

int currentPlayer() {
    const GameMap* map = coreState().currentMap.get();
    return map == nullptr ? -1 : map->actplayer;
}

std::string runAITurn() {
    GameMap* map = coreState().currentMap.get();
    if (map == nullptr) {
        return "no game loaded (loadMap, loadGame)";
    }
    return catchingAscErrors([&] {
        // What iterateToNextPlayer() in turncontrol.cpp does for a computer player, without a
        // display; then the next player whose turn it is becomes the current player.
        const int player = map->getCurrentPlayer().getPosition();
        map->beginTurn();
        runai(map, player, nullptr);
        map->endTurn();
        const int nextPlayer = findNextPlayer(map);
        if (nextPlayer <= player) {
            map->endRound();
        }
        map->actplayer = static_cast<decltype(map->actplayer)>(nextPlayer);
    });
}

}  // namespace ascadapter
