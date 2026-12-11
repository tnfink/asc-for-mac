// AscMenus.swift - The menus with ASC's user actions in the Mac menu bar (TASK-0036). They
// replace ASC's own menu bar (Menu::setup() in thirdparty/asc/source/asc-mainscreen.cpp) and
// follow Apple's Human Interface Guidelines; the mapping of ASC's items is documented in
// doc/buildAndTest.md ("Menus").

import AppKit

/// An item of the Mac menu that triggers one of ASC's user actions.
struct AscMenuItem: Equatable, Sendable {
    /// The title in the Mac menu.
    let title: String
    /// The name of ASC's user action (enum `tuseractions` in thirdparty/asc/source/sg.h).
    let action: String
    /// The key equivalent (empty for none); with `modifiers`, e.g. "s" with Cmd for Cmd+S.
    var key: String = ""
    var modifiers: NSEvent.ModifierFlags = [.command]
}

/// An entry of a menu: an item with an ASC action or a separator.
enum AscMenuEntry: Equatable, Sendable {
    case item(AscMenuItem)
    case separator

    static func action(
        _ title: String, _ action: String, key: String = "", modifiers: NSEvent.ModifierFlags = [.command]
    ) -> AscMenuEntry {
        .item(AscMenuItem(title: title, action: action, key: key, modifiers: modifiers))
    }

    var item: AscMenuItem? {
        if case .item(let item) = self { return item }
        return nil
    }
}

/// A menu with ASC's user actions, or the ASC part of a menu of the app (app menu, View menu).
struct AscMenu: Equatable, Sendable {
    let title: String
    let entries: [AscMenuEntry]

    init(_ title: String, _ entries: AscMenuEntry...) {
        self.title = title
        self.entries = entries
    }

    var items: [AscMenuItem] { entries.compactMap(\.item) }
}

/// The ASC actions in the Mac menu bar, in the order of the menu bar.
@MainActor
enum AscMenus {
    /// ASC's settings, in the app menu below About and Licenses (replace ASC's Global menu).
    static let appMenuSettings = AscMenu(
        AppInfo.name,
        .action("Settings…", "ua_gamepreferences", key: ","),
        .action("Sound Settings…", "ua_soundDialog"),
        .action("Email Settings…", "ua_emailOptions"))

    static let game = AscMenu(
        "Game",
        .action("Main Menu…", "ua_mainmenu"),
        .separator,
        .action("New Game…", "ua_newGame", key: "n"),
        .separator,
        .action("Load Game…", "ua_loadgame", key: "o"),
        .action("Load Most Recent Game", "ua_loadrecentgame", key: "o", modifiers: [.command, .shift]),
        .action("Save Game…", "ua_savegame", key: "s"),
        .separator,
        .action("Continue Network Game…", "ua_continuenetworkgame"),
        .action("Continue Most Recent Network Game", "ua_continuerecentnetworkgame"),
        .action("Change Password…", "ua_changepassword"),
        .action("Supervise Network Game…", "ua_networksupervisor"),
        .separator,
        .action("Diplomacy…", "ua_setupalliances"),
        .action("Transfer Unit Control…", "ua_giveunitaway"),
        .action("Transfer Resources…", "ua_settribute"),
        .action("Choose Technology…", "ua_chooseTechnology"),
        .action("Cancel Research…", "ua_cancelResearch"),
        .separator,
        .action("Edit Player Data…", "ua_editPlayerData"))

    static let edit = AscMenu(
        "Edit",
        .action("Undo", "ua_undo", key: "z"),
        .action("Redo", "ua_redo", key: "z", modifiers: [.command, .shift]))

    /// ASC's View items, in the View menu before Enter Full Screen.
    static let view = AscMenu(
        MainMenu.viewMenuTitle,
        .action("Toggle Resource View", "ua_changeresourceview"),
        .action("Toggle Unit Shading", "ua_toggleunitshading"),
        .action("Show Pipeline Net", "ua_viewPipeNet"),
        .action("Show Visibility Range", "ua_visibilityInfo"),
        .separator,
        .action("Show Reaction Fire", "ua_viewReactionfireOverlay"),
        .action("Show Unit Info", "ua_viewUnitinfoOverlay", key: "1"),
        .action("Show Unit Experience", "ua_viewUnitexperienceOverlay", key: "2"),
        .separator,
        .action("Button Panel", "ua_viewButtonPanel"),
        .action("Wind Panel", "ua_viewWindPanel"),
        .action("Unit Info Panel", "ua_viewUnitInfoPanel"),
        .action("Overview Map Panel", "ua_viewOverviewMapPanel"),
        .action("Map Control Panel", "ua_viewMapControlPanel"),
        .separator,
        .action("Increase Map Zoom", "ua_increase_zoom"),
        .action("Decrease Map Zoom", "ua_decrease_zoom"),
        .action("Reset Map Zoom", "ua_reset_zoom"))

    static let actionMenu = AscMenu(
        "Action",
        .action("Manage Actions…", "ua_actionManager"),
        .action("Manage Pending Tasks…", "ua_taskManager"),
        .action("Run All Pending Tasks", "ua_runOpenTasks", key: "t"),
        .separator,
        .action("Save Script…", "ua_writeLuaCommands"),
        .action("Run Script…", "ua_runLuaCommands"))

    static let info = AscMenu(
        "Info",
        .action("Vehicle Types…", "ua_vehicleinfo"),
        .action("Unit Weapon Range", "ua_viewunitweaponrange"),
        .action("Unit Movement Range", "ua_viewunitmovementrange"),
        .action("Game Time…", "ua_GameStatus"),
        .action("Unit Set Information…", "ua_UnitSetInfo"),
        .action("Unit Guide…", "ua_unitGuideDialog"),
        .action("Terrain…", "ua_viewterraininfo"),
        .action("Unit Weight…", "ua_unitweightinfo"),
        .separator,
        .action("Research…", "ua_researchinfo"),
        .action("Play Time…", "ua_showPlayerSpeed"),
        .action("Cargo Summary…", "ua_cargosummary"),
        .action("Unit Summary…", "ua_unitsummary"),
        .separator,
        .action("Unit Production Analysis…", "ua_unitproductionanalysis"),
        .action("Mining Station Analysis…", "ua_showMiningPower"))

    static let message = AscMenu(
        "Message",
        .action("New Message…", "ua_newmessage"),
        .action("New Reminder…", "ua_createReminder", key: "r"),
        .action("View Queued Messages…", "ua_viewqueuedmessages"),
        .action("View Sent Messages…", "ua_viewsentmessages"),
        .action("View Received Messages…", "ua_viewreceivedmessages"),
        .separator,
        .action("View Public Journal…", "ua_viewjournal"),
        .action("Write Public Journal Entry…", "ua_editjournal"))

    static let tools = AscMenu(
        "Tools",
        .action("Save Map as PNG…", "ua_writemaptopcx"),
        .action("Save Screen as PCX", "ua_writescreentopcx"),
        .action("Select Graphic Set…", "ua_selectgraphicset"),
        .separator,
        .action("Go to Coordinate…", "ua_gotoPosition", key: "g"))

    /// ASC's Debug menu; only in Debug builds of the app (see `includesDebugMenu`).
    static let debug = AscMenu(
        "Debug",
        .action("Show ASC Search Path", "ua_showsearchdirs"),
        .action("SDL Settings", "ua_SDLinfo"),
        .action("Locate File…", "ua_locatefile"),
        .action("Test Messages", "ua_testMessages"),
        .action("View Font", "ua_viewfont"),
        .action("Memory Footprint", "ua_getMemoryFootprint"),
        .action("Show Event Status", "ua_eventInfo"),
        .separator,
        .action("Clear Image Cache", "ua_clearImageCache"),
        .action("Reload Dialog Theme", "ua_reloadDlgTheme"),
        .action("Repaint Display", "ua_repaint"),
        .separator,
        .action("Resource Analysis", "ua_resourceAnalysis"),
        .action("Show Tech Adapter", "ua_showTechAdapter"),
        .action("Calculate Airplane Endurance", "ua_showUnitEndurance"),
        .action("Show Game Parameters", "ua_GameParameterInfo"),
        .action("Recompute View", "ua_recompteview"),
        .action("Create Unit Cost List", "ua_createUnitCostList"),
        .separator,
        .action("Benchmark without View Calculation", "ua_benchgamewov"),
        .action("Benchmark with View Calculation", "ua_benchgamewv"),
        .action("Compiler Benchmark (AI)", "ua_aibench"),
        .separator,
        .action("Unit AI Properties", "ua_unitAiOptions"),
        .separator,
        .action("Show Packages Used by Map", "ua_showUsedPackages"),
        .action("Show Unit Movement Info", "ua_unitMovementInfo"),
        .action("Set Game to Require This Program Version", "ua_requireThisGameVersion"))

    static let help = AscMenu(
        "Help",
        .action("Keys…", "ua_help"),
        .action("Map Layers…", "ua_viewlayerhelp"),
        .separator,
        .action("About Advanced Strategic Command…", "ua_viewaboutmessage"))

    /// Whether the Debug menu is shown: only in Debug builds, not in the released app.
    static var includesDebugMenu: Bool {
        #if DEBUG
            true
        #else
            false
        #endif
    }

    /// All menus and menu parts with ASC actions; the Debug menu only if `includingDebug`.
    static func all(includingDebug: Bool = includesDebugMenu) -> [AscMenu] {
        [appMenuSettings, game, edit, view, actionMenu, info, message, tools]
            + (includingDebug ? [debug] : []) + [help]
    }

    /// Creates the Mac menu items of `menu`'s entries, each sending its action to `target`.
    static func makeItems(of menu: AscMenu, target: AscMenuController) -> [NSMenuItem] {
        menu.entries.map { entry in
            guard let item = entry.item else { return .separator() }
            let menuItem = NSMenuItem(
                title: item.title,
                action: #selector(AscMenuController.performAscAction(_:)),
                keyEquivalent: item.key
            )
            menuItem.keyEquivalentModifierMask = item.modifiers
            menuItem.representedObject = item.action
            menuItem.target = target
            return menuItem
        }
    }

    /// Creates a menu bar item with a submenu of `menu`'s entries.
    static func makeMenuBarItem(of menu: AscMenu, target: AscMenuController) -> NSMenuItem {
        let menuBarItem = NSMenuItem()
        let submenu = NSMenu(title: menu.title)
        for item in makeItems(of: menu, target: target) {
            submenu.addItem(item)
        }
        menuBarItem.submenu = submenu
        return menuBarItem
    }
}

/// The target of the menu items with ASC actions. AppKit asks it before showing a menu or
/// using a key equivalent whether an item is enabled; unavailable items are dimmed, as Apple's
/// Human Interface Guidelines require (see `Game.isActionAvailable`).
@MainActor
final class AscMenuController: NSObject, NSMenuItemValidation {
    @objc func performAscAction(_ sender: NSMenuItem) {
        guard let action = sender.representedObject as? String else { return }
        Game.requestAction(action)
    }

    func validateMenuItem(_ menuItem: NSMenuItem) -> Bool {
        guard menuItem.action == #selector(performAscAction(_:)),
            let action = menuItem.representedObject as? String
        else { return false }
        return Game.isActionAvailable(action)
    }
}
