// MainMenu.swift - The menu bar of asc-for-mac, built with AppKit.

import AppKit

@MainActor
enum MainMenu {
    /// The target of the menu items with ASC's user actions (see AscMenus.swift).
    private static let ascMenuController = AscMenuController()

    /// Creates the menu bar in the order of Apple's Human Interface Guidelines: the app menu
    /// (About, Licenses, ASC's settings, Quit with Cmd+Q), Game, Edit, View (ASC's view items and
    /// Enter/Exit Full Screen with Ctrl+Cmd+F), ASC's menus Action, Info, Message, Tools, Debug
    /// (only in Debug builds) and Help. The menus replace ASC's own menu bar (TASK-0036).
    static func make(appDelegate: AppDelegate) -> NSMenu {
        let mainMenu = NSMenu()
        mainMenu.addItem(makeAppMenuItem(appDelegate: appDelegate))
        mainMenu.addItem(AscMenus.makeMenuBarItem(of: AscMenus.game, target: ascMenuController))
        mainMenu.addItem(AscMenus.makeMenuBarItem(of: AscMenus.edit, target: ascMenuController))
        mainMenu.addItem(makeViewMenuItem())
        var ascMenus = [AscMenus.actionMenu, AscMenus.info, AscMenus.message, AscMenus.tools]
        if AscMenus.includesDebugMenu {
            ascMenus.append(AscMenus.debug)
        }
        for menu in ascMenus {
            mainMenu.addItem(AscMenus.makeMenuBarItem(of: menu, target: ascMenuController))
        }
        let helpMenuItem = AscMenus.makeMenuBarItem(of: AscMenus.help, target: ascMenuController)
        mainMenu.addItem(helpMenuItem)
        NSApplication.shared.helpMenu = helpMenuItem.submenu
        return mainMenu
    }

    /// The app menu: About, Licenses, ASC's settings and Quit.
    private static func makeAppMenuItem(appDelegate: AppDelegate) -> NSMenuItem {
        let appMenuItem = NSMenuItem()
        let appMenu = NSMenu(title: AppInfo.name)

        let aboutItem = NSMenuItem(
            title: "About \(AppInfo.name)",
            action: #selector(AppDelegate.showAboutWindow(_:)),
            keyEquivalent: ""
        )
        aboutItem.target = appDelegate
        appMenu.addItem(aboutItem)
        let licensesItem = NSMenuItem(
            title: "Licenses…",
            action: #selector(AppDelegate.showLicensesWindow(_:)),
            keyEquivalent: ""
        )
        licensesItem.target = appDelegate
        appMenu.addItem(licensesItem)
        appMenu.addItem(.separator())
        for item in AscMenus.makeItems(of: AscMenus.appMenuSettings, target: ascMenuController) {
            appMenu.addItem(item)
        }
        appMenu.addItem(.separator())
        appMenu.addItem(
            NSMenuItem(
                title: "Quit \(AppInfo.name)",
                action: #selector(NSApplication.terminate(_:)),
                keyEquivalent: "q"
            )
        )

        appMenuItem.submenu = appMenu
        return appMenuItem
    }

    /// The title of the View menu.
    static let viewMenuTitle = "View"

    /// The View menu with ASC's view items and the standard full-screen item at its end. The
    /// full-screen action goes to the key window (the game window), which AppKit switches
    /// between full screen and a window; AppKit also changes the title to "Exit Full Screen"
    /// while the window is in full screen (TASK-0028).
    private static func makeViewMenuItem() -> NSMenuItem {
        let viewMenuItem = NSMenuItem()
        let viewMenu = NSMenu(title: viewMenuTitle)
        for item in AscMenus.makeItems(of: AscMenus.view, target: ascMenuController) {
            viewMenu.addItem(item)
        }
        viewMenu.addItem(.separator())
        let fullScreenItem = NSMenuItem(
            title: "Enter Full Screen",
            action: #selector(NSWindow.toggleFullScreen(_:)),
            keyEquivalent: "f"
        )
        fullScreenItem.keyEquivalentModifierMask = [.control, .command]
        viewMenu.addItem(fullScreenItem)
        viewMenuItem.submenu = viewMenu
        return viewMenuItem
    }
}
