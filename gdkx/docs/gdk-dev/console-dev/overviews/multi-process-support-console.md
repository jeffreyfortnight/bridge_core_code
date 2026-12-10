---
author: jgup
title: "Multi-process support for Console"
description: "Describes multi-process limitations on Xbox One and Xbox Series consoles and why games shouldn't use multi-process."
kindex:
  - multi-process
  - CreateProcess
  - console multi-process limitations
ms.author: jgup
ms.topic: article
ms.date: '03/26/2026'
permissioned-type: private
---

# Multi-process support for Console

Xbox One and Xbox Series consoles don't support multi-process games. Use this feature cautiously.

You can call the `CreateProcess` function to create multiple processes in the game's virtual machine (VM), but this approach has the following limitations.

## Limitations

- **Graphics:** Only a single process and device can use graphics at any time.
- **Audio:** Only a single process can use audio at any time.
- **Gaming Runtime Service (GRTS):** GRTS and the user APIs don't work across multiple processes.
- **Gamepad input:** Gamepad input doesn't work across multiple processes.

> [!IMPORTANT]
> Don't use `CreateProcess` to run multi-process games on Xbox consoles. Design your game to run within a single process. 

While multiple game processes aren't supported, games can create multiple processes as long as they keep the limitations in mind. One common and supported example is using `CreateProcess` to create an out-of-game process for handling crash dumps. The `AdvancedExceptionHandling` sample demonstrates this usage. 

A game may want to use `CreateProcess` to allow the creation of separate executables for things like single-player versus multi-player. On PC, having separate processes allows different teams to work on those game modes at the same time. On console, the developers need to turn those separate processes into a load-on-demand DLL. The game can have a shell executable that includes maybe just the front end. When the user selects a game mode, the matching DLL is loaded and executed. The shell executable handles all the GRTS and user APIs, input, exposing graphics, and other services to the matching DLL. The load-on-demand model allows the game developers to have a single game process while maintaining the ability to easily partition development across teams.