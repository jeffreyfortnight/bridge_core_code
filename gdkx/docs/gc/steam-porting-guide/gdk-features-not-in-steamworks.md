---
author: sdgmiller
title: "GDK features not in Steamworks"
description: "Describes the features in the GDK that don't have a Steamworks equivalent."
kindex:
- GDK features not in Steamworks
- Xbox services, GDK features not in Steamworks
- Xbox services, Steamworks
ms.author: jahiggin
ms.topic: conceptual
edited: 05/05/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# Microsoft Game Development Kit features not in Steamworks

## Sandboxes
Sandboxes are isolated environments for you to test features in while developing without exposing them to any other
environment, including the retail environment that users see. You can create sandboxes in Partner Center, and change
which sandbox you're currently in on your machine with the 
[Xbox services PC Sandbox Switcher (XblPCSandbox.exe)](https://learn.microsoft.com/gaming/gdk/_content/gc/live/test-release/tools/live-pc-sandbox-switcher). Each
sandbox can have different achievements, stats, leaderboards, and other information assigned to it that won't affect
other sandboxes. They can be extremely helpful to test different features when developing. For more information,
see [Xbox services Sandboxes overview](https://learn.microsoft.com/gaming/gdk/_content/gc/live/test-release/sandboxes/live-setup-sandbox).

## Event-based achievements and stats
In addition to the more manually tracked title-managed achievements and stats system that exists in the Microsoft Game Development Kit (GDK), and more
closely resembles the system that Steamworks uses, the Microsoft Game Development Kit (GDK) also has a telemetry-based system for tracking stats and
achievement progress. It's known as *event-based achievements and stats*. This system allows you to send
information about actions that a user takes and lets the API handle calculations and follow-up actions, rather than making
this the responsibility of the game's code.  

## Xbox Play Anywhere
Because the Microsoft Game Development Kit (GDK) is used across console and PC games, integrating features on both platforms can enable the Xbox Play
Anywhere capability for your game. Games with Xbox Play Anywhere can be accessed by the same user on both console and PC, with
their data shared across the two platforms.