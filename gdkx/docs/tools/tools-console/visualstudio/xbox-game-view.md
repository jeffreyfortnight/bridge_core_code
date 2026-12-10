---
author: aablackm
title: "Xbox Game View"
description: "Describes the Xbox Game View tool window in Visual Studio."
kindex:
- Visual Studio Xbox Game View
- Xbox Game View
- Game View
- Remote View
ms.author: stevenpr
ms.topic: article
edited: 01/20/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox Game View

This topic describes the Xbox Game View tool window, which the Microsoft Game Development Kit (GDK) installs into the Visual Studio shell. Xbox Game View displays a video stream of the game that's currently running on the console and that appears selected in [Xbox Gaming Explorer](./xbox-gaming-explorer.md).

By default, Xbox Game View becomes visible whenever the debugger starts from within Visual Studio. The following screenshot shows Xbox Game View docked when the debugger is running.

![Screenshot that shows Xbox Game View docked when the debugger is running](vs_xbox_game_view.png)

If you don't want **Xbox Game View** to appear when the debugger starts, close the view while in a debug session. The view will no longer appear automatically the next time you start the debugger.

To show the view while not debugging, or to restore it if you've removed it from a debug session, select the **Xbox Game View** menu item from the **Xbox Extensions** menu, as shown in the following screenshot.

![Screenshot of Xbox Game View on the Extensions menu](vs_xbox_game_view_menu_item.png)

Xbox Game View is a read-only view that you can use as a debugging aid. If you need to interact with the console from your desktop (development) PC, use the [Remote Control feature in Xbox Manager](../xbom/manager-tool-gamepad-input.md). Xbox Game View provides a context menu for opening Xbox Manager, as shown in the following screenshot.

![Screenshot that shows the Xbox Game View context menu](vs_xbox_game_view_context_menu.png)

## See also

[Visual Studio](./gr-vs-debugging-with-visualstudio.md)  

[Remote control ](../xbom/manager-tool-gamepad-input.md)  

