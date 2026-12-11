// FacadeTests.swift - Tests of the facade between the Swift app and the ASC core.

import AscFacade
import CxxStdlib
import Testing

@testable import ASCforMac

struct FacadeTests {
    @Test func ascVersionComesFromTheAscCore() {
        let version = String(ascfacade.ascVersion())
        // The ASC core in thirdparty/asc/ has version 2.6.99.0 (see doc/thirdparty.md).
        #expect(version.hasPrefix("2."))
        #expect(version.split(separator: ".").count >= 3)
    }

    @Test func theUserActionsOfTheMacMenuAreKnown() {
        for name in ["ua_savegame", "ua_undo", "ua_redo", "ua_gamepreferences", "ua_viewaboutmessage"] {
            #expect(ascfacade.isKnownUserAction(std.string(name)), "\(name)")
        }
        // The app's Quit replaces ASC's Quit.
        #expect(!ascfacade.isKnownUserAction(std.string("ua_exitgame")))
        #expect(!ascfacade.isKnownUserAction(std.string("no_such_action")))
    }

    @Test @MainActor func everyActionOfTheMacMenusIsKnownByTheFacade() {
        for item in AscMenus.all(includingDebug: true).flatMap(\.items) {
            #expect(ascfacade.isKnownUserAction(std.string(item.action)), "\(item.action)")
        }
    }

    @Test func userActionsAreNotAvailableWithoutTheGame() {
        // The tests run without ASC's game window, so nothing is available or can be queued.
        #expect(!ascfacade.isUserActionAvailable(std.string("ua_savegame")))
        #expect(!ascfacade.isUserActionAvailable(std.string("ua_undo")))
        #expect(!ascfacade.requestUserAction(std.string("ua_savegame")))
        #expect(!ascfacade.isUserActionAvailable(std.string("no_such_action")))
        #expect(!ascfacade.requestUserAction(std.string("no_such_action")))
    }

    @Test @MainActor func theAppDoesNotRequestActionsWhileTheGameDoesNotRun() {
        #expect(!Game.isActionAvailable("ua_savegame"))
        // Does nothing without the game (no crash, nothing queued).
        Game.requestAction("ua_savegame")
        #expect(!ascfacade.isUserActionAvailable(std.string("ua_savegame")))
    }
}
