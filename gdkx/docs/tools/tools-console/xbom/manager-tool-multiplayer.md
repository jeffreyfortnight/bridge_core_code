---
title: "Testing multiplayer scenarios"
description: "Describes how you can use Xbox Manager when testing multiplayer scenarios."
author: KevinAsgari
kindex:
- "Xbox Manager, multiplayer"
- multiplayer, Xbox Manager
ms.topic: article
ms.date: 05/30/2023
permissioned-type: private
---

# Best practices for using Xbox Manager when testing multiplayer scenarios

Testing multiplayer scenarios usually involves managing multiple dev kit consoles. In this topic we'll discuss how you can best use Xbox Manager to test multiplayer scenarios on remote dev kits.

## Large group scenarios (5 or more consoles)

When you have five or more consoles, Xbox Manager is mostly used for monitoring the state of each console. For example, you may want to make sure that your game is started on each console and is in a state that is ready to join a multiplayer game. You may also want to monitor if the game crashes or freezes on a particular dev kit.

To enable this scenario in Xbox Manager, do the following:

1. Make sure that all of the consoles you want to monitor have been added to Xbox Manager. If any consoles are missing, click the **Add a Console** button to add them.
1. Click the **Create a Group** button to open the **Create a group** dialog.
1. Select all the consoles that you want in the group, give the group a name, and click the **Create** button.
1. On the left pane, under **GROUPS**, select the group.
1. Switch to the **Remote Control** tab to see video streams from all of the consoles.

**Remarks:**

- You are limited to 4 consoles to display in **High FPS** mode, the rest of the console thumbnails will use **Low FPS** mode, which limits the refresh rate to between 0.5 and 1 frame per second.
- If you add more than 64 consoles to a group, only 64 will be rendered. Use another Xbox Manager instance on a different PC if you need to monitor more than 64 consoles at once.
- The specs of your dev PC and your network bandwidth will affect how many consoles can effectively be viewed at once.
- If you want to push new builds to all of the consoles, or execute scripts on all of the consoles, we recommend that you use the [Command-line tools](../commandlinetools/commandlinetools.md) to remotely run scripts and commands on the consoles.
- For group remote view, all consoles must be set to use Real-time Streaming Protocol (RTSP) and not Game Streaming mode.

## Small group scenarios (2 to 4 consoles)

If you are testing multiplayer on 2-4 consoles, you can use Xbox Manager to remotely control the games on each console from a single dev PC. Alternatively, you can use Xbox Manager in high FPS mode to remotely spectate game play while testers play directly on each console.

Some features of Xbox Manager that you can use with 4 or less remote consoles:

- You can use **High FPS** mode for up to 4 consoles.
- You can map up to 4 physical controllers to your Xbox Manager instance, so you can map a controller to each remote console and remotely control each console.

**Remarks:**

- Xbox Manager does not handle the share button on mapped physical controllers, so you can't use the controllers to trigger game DVR recordings on the consoles. You can use GameBar or other video capture software on the dev PC to record output from Xbox Manager.
- The streaming resolution displayed in Xbox Manager is limited to 1080p.

## Single console multiplayer

Xbox Manager is also useful for testing co-op and split screen multiplayer on a single remote console, since you can map up to 4 physical controllers to different players.

You can map multiple virtual controllers, but only 1 virtual controller can be active at a time. This may be acceptable in turn based multiplayer games.

Since you are connected to a single console, you can use Game Streaming mode as the streaming technology if latency is a concern or if your network is not stable.

## See also

For more information on managing multiple remote dev kits from a single instance of Xbox Manager, see the following topics:

- [Group remote control](./manager-tool-group-remote-control.md).
- [Managing consoles and groups](./manager-tool-groups.md)


