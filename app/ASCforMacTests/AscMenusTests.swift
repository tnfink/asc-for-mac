// AscMenusTests.swift - Tests of the Mac menus that replace ASC's menu bar (TASK-0036).

import AppKit
import Foundation
import Testing

@testable import ASCforMac

@MainActor
struct AscMenusTests {
    /// The user actions of ASC's menu bar, read from Menu::setup() in ASC's source code
    /// (thirdparty/asc/source/asc-mainscreen.cpp), without the commented-out items.
    private static func ascMenuBarActions() throws -> [String] {
        let source = URL(filePath: #filePath)
            .deletingLastPathComponent().deletingLastPathComponent().deletingLastPathComponent()
            .appending(path: "thirdparty/asc/source/asc-mainscreen.cpp")
        let text = try String(contentsOf: source, encoding: .utf8)
        let start = try #require(text.range(of: "void Menu::setup()"))
        let end = try #require(text.range(of: "\n}\n", range: start.upperBound..<text.endIndex))
        let pattern = /addbutton\s*\(\s*"[^"]*",\s*(ua_\w+)/
        return text[start.upperBound..<end.lowerBound]
            .split(separator: "\n")
            .filter { !$0.trimmingCharacters(in: .whitespaces).hasPrefix("//") }
            .compactMap { line in line.firstMatch(of: pattern).map { String($0.1) } }
    }

    private var allActions: [String] {
        AscMenus.all(includingDebug: true).flatMap(\.items).map(\.action)
    }

    @Test func everyItemOfAscsMenuBarIsInTheMacMenusExceptQuit() throws {
        let ascActions = try Self.ascMenuBarActions()
        #expect(ascActions.count > 80)
        #expect(ascActions.contains("ua_exitgame"))
        #expect(Set(allActions) == Set(ascActions).subtracting(["ua_exitgame"]))
        #expect(allActions.count == Set(allActions).count, "an action is in the Mac menus twice")
    }

    @Test func theDebugMenuIsOnlyInDebugBuilds() {
        #expect(AscMenus.all(includingDebug: true).contains(AscMenus.debug))
        #expect(!AscMenus.all(includingDebug: false).contains(AscMenus.debug))
        #if DEBUG
            #expect(AscMenus.includesDebugMenu)
        #else
            #expect(!AscMenus.includesDebugMenu)
        #endif
    }

    @Test func theShortcutsAreThoseOfTheTask() {
        // The table in aitasks/TASK-0036 (Cmd instead of ASC's Ctrl, no conflicts with
        // standard Mac shortcuts).
        let command: NSEvent.ModifierFlags = [.command]
        let shiftCommand: NSEvent.ModifierFlags = [.command, .shift]
        var expected: [String: (String, NSEvent.ModifierFlags)] = [:]
        expected["ua_gamepreferences"] = (",", command)
        expected["ua_newGame"] = ("n", command)
        expected["ua_loadgame"] = ("o", command)
        expected["ua_loadrecentgame"] = ("o", shiftCommand)
        expected["ua_savegame"] = ("s", command)
        expected["ua_undo"] = ("z", command)
        expected["ua_redo"] = ("z", shiftCommand)
        expected["ua_runOpenTasks"] = ("t", command)
        expected["ua_createReminder"] = ("r", command)
        expected["ua_gotoPosition"] = ("g", command)
        expected["ua_viewUnitinfoOverlay"] = ("1", command)
        expected["ua_viewUnitexperienceOverlay"] = ("2", command)
        let items = AscMenus.all(includingDebug: true).flatMap(\.items)
        let withShortcut = items.filter { !$0.key.isEmpty }
        #expect(Set(withShortcut.map(\.action)) == Set(expected.keys))
        for item in withShortcut {
            let (key, modifiers) = expected[item.action] ?? ("", [])
            #expect(item.key == key && item.modifiers == modifiers, "\(item.title)")
        }
        // No two items share a shortcut.
        let shortcuts = withShortcut.map { "\($0.modifiers.rawValue)-\($0.key)" }
        #expect(shortcuts.count == Set(shortcuts).count)
    }

    @Test func theMenuBarFollowsTheMacStructure() throws {
        let mainMenu = MainMenu.make(appDelegate: AppDelegate())
        let titles = mainMenu.items.map { $0.submenu?.title ?? "" }
        var expected = [AppInfo.name, "Game", "Edit", "View", "Action", "Info", "Message", "Tools"]
        if AscMenus.includesDebugMenu {
            expected.append("Debug")
        }
        expected.append("Help")
        #expect(titles == expected)

        let appMenu = try #require(mainMenu.items.first?.submenu)
        let appTitles = appMenu.items.map(\.title)
        #expect(appTitles.contains("Settings…"))
        #expect(appTitles.contains("Sound Settings…"))
        #expect(appTitles.contains("Email Settings…"))
        #expect(appTitles.last == "Quit \(AppInfo.name)")
        let gameMenu = try #require(mainMenu.items[1].submenu)
        #expect(gameMenu.items.first?.title == "Main Menu…")
        let editMenu = try #require(mainMenu.items[2].submenu)
        #expect(editMenu.items.map(\.title) == ["Undo", "Redo"])
        let viewMenu = try #require(mainMenu.items[3].submenu)
        #expect(viewMenu.items.last?.title == "Enter Full Screen")
        #expect(NSApplication.shared.helpMenu === mainMenu.items.last?.submenu)
    }

    @Test func itemsAreDimmedWhileTheGameDoesNotRun() throws {
        // The tests run without the game, like the app with --no-game: every ASC item is
        // dimmed, but stays visible (Apple's Human Interface Guidelines).
        let controller = AscMenuController()
        let menu = AscMenus.makeMenuBarItem(of: AscMenus.game, target: controller).submenu
        let items = try #require(menu).items.filter { !$0.isSeparatorItem }
        #expect(items.count == AscMenus.game.items.count)
        for item in items {
            #expect(!item.isHidden)
            #expect(!controller.validateMenuItem(item), "\(item.title)")
        }
        // Choosing an item without the game does nothing.
        controller.performAscAction(items[0])
        // Items of other targets are not validated by the controller.
        #expect(!controller.validateMenuItem(NSMenuItem(title: "Other", action: nil, keyEquivalent: "")))
    }
}
