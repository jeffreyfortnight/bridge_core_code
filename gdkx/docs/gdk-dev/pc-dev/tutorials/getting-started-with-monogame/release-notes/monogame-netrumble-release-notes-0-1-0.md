---
author: zachhooper
ms.author: zachhooper
title: "XBOX MonoGame NetRumble Sample v0.1.0 Release"
description: "Describes the v0.1.0 release of the XBOX MonoGame NetRumble sample, a complete MonoGame multiplayer game that shows the Microsoft GDK, XBOX services, and PlayFab working together in one running title."
kindex:
- Release notes
- XBOX MonoGame NetRumble sample
- MonoGame, release notes
- MonoGame XBOX NetRumble sample release notes
- XBOX services, MonoGame multiplayer sample
ms.topic: article
edited: 09/28/2026
ms.date: '09/28/2026'
permissioned-type: public
---

# XBOX MonoGame NetRumble Sample v0.1.0 Release

***Release date: September 23, 2026***

[XBOX MonoGame NetRumble](https://aka.ms/XBOXMonoGameSample) is a complete, playable MonoGame multiplayer game that shows the Microsoft GDK, XBOX services, and PlayFab working together in one running title. Where the [MonoGame framework](https://docs.monogame.net/) gives you the game loop, rendering, and content pipeline, and [XBOX GDK.NET](https://aka.ms/XBOXGDKDOTNET) gives you managed access to the platform, NetRumble shows you what to build with them. This article summarizes the initial **v0.1.0** release.

The game is a 2D top-down space shooter with a twenty-weapon arsenal, and it is deliberately the least interesting part. It exists to supply a real session, a real player roster, and real match events for the platform integrations to act on.

## Why it's useful

* **One title, not isolated snippets.** Sign-in, session discovery, networking, voice, privacy, moderation, achievements, and saves are wired together in a game you can run end to end, so you can see the call ordering, failure handling, and lifecycle work that per-API examples leave out.
* **One set of game sources builds twice.** The same C# compiles to CoreCLR on the desktop and NativeAOT for XBOX Series X|S, and contains no `#if` for either target. A conditional in game code is treated as a signal that something belongs behind the platform abstraction instead.
* **A managed platform layer with no hand-written interop.** The sample is built on XBOX GDK.NET, so the GDK's asynchronous model arrives as ordinary `Task`, and no `IntPtr`, `HRESULT`, `XUserHandle`, or SDK struct appears in any signature the game can see.
* **A boundary that proved itself.** The sample originally shipped a hand-written P/Invoke layer. Replacing it with XBOX GDK.NET changed no file in the game or simulation projects, and deleted the interop bridge outright.
* **A head start on certification.** Privilege checks, per-player mute, block and avoid enforcement, text verification before user-authored content is published, and player reporting are all implemented.

## What it demonstrates

* GDK sign-in exchanged for a PlayFab identity, with a dedicated progress screen.
* Join-code session discovery with PlayFab Lobby, plus joinable friends, activity publishing, and join-from-guide invites.
* PlayFab Party as the match transport, with voice and in-match typed text, and speech-to-text captions.
* Multiplayer and communications privilege checks, and privacy enforcement for mute, block, and avoid.
* One-shot and incremental achievement progress driven by match events.
* Roaming cloud save through GDK connected storage (`XGameSave`), with a PlayFab user-data tier selectable at build time.
* Suspend, resume, constrain, and account-change handling, and controller association through the GDK user and device APIs.
* Connectivity detection before online play is offered.
* Marshalling every asynchronous completion onto the single frame-pumped thread, which is why the gameplay, UI, and netcode contain no locks and no dispatcher.

## Supported versions

| Component | XBOX on PC | XBOX Series X\|S |
|---|---|---|
| MonoGame | 3.8.5, from NuGet | 3.8.5, built from source with the console repositories |
| MonoGame target | `MonoGamePlatform` set to `WindowsDX12` | The MonoGame XBOX targets |
| Target framework | `net9.0-windows` | `net8.0` |
| .NET runtime | CoreCLR, JIT | NativeAOT |
| Microsoft GDK | Edition 260403 or later | Edition 260403 or later, with the XBOX extensions |
| Toolchain | .NET 9 SDK or later | Visual Studio 2026 (18.x) with the C++ workload, or Visual Studio 2022 with the v143 toolset |

GDK edition 260403 is a hard floor for both targets. XBOX GDK.NET binds every Gaming Runtime entry point through `xgameruntime.thunks.dll`, and editions up to 260400 export fewer entry points than it binds, so they fail at the first call to a missing name. XBOX GDK.NET is generated against and pinned to edition 260404.

The console target framework is pinned to `net8.0` by the ahead-of-time compilation toolchain, not by anything the game code needs.

## Requirements

* **.NET 9 SDK or later**, which is also MonoGame 3.8.5's own minimum.
* **Windows.** The GDK, PlayFab, and Party binaries are Windows-only.
* **XBOX GDK.NET, cloned beside this repository in a folder named `gdk-dotnet`.** It is not on NuGet and is reached by relative path, so it is a prerequisite for every build, not just the console one. Set the `GdkNetRoot` property to put it elsewhere.
* **A Microsoft GDK edition**, 260403 or later, for every GDK-backed path.
* Exporting to XBOX Series X|S additionally requires the **GDK with the XBOX extensions**, an NDA XBOX developer program membership, an authorized devkit, and access to the MonoGame console repositories. For how to request those, see [Get access to MonoGame for XBOX consoles](gc-get-started-monogame.md#get-access-to-monogame-for-xbox-consoles).

The registered XBOX-on-PC path also needs GDK PC tooling, an authorized sandbox and title, and a matching test account from that sandbox. Registration alone does not grant service access. The repository's configuration guide walks these steps in order and lists what runs without the full set.

> [!NOTE]
> NetRumble is a source-only reference under the MIT license, not a certified title or a product. The GDK, PlayFab, Party, and XBOX GDK.NET dependencies still require their own installs and license acceptance.

## Known limitations

* Some assets are placeholders rather than certification-compliant art, including the controller glyphs and the store logos referenced by the packaging configurations.
* The sample uses PlayFab Lobby discovery rather than PlayFab Matchmaking queues or tickets.
* The game is a single four-player free-for-all deathmatch. There are no game modes, no leaderboards, and no host migration or join-in-progress.

## Get started

* **XBOX MonoGame NetRumble:** [gaming-microsoft/monogame-rumble](https://aka.ms/XBOXMonoGameSample) - Clone XBOX GDK.NET beside it as `gdk-dotnet`, then `dotnet build NetRumble.slnx /p:NoWarn=NU1603` and `dotnet run --project src\NetRumble.Game`.
* **XBOX GDK.NET:** [microsoft/XBOX-GDK-dotnet](https://aka.ms/XBOXGDKDOTNET) - The managed projection of the GDK, XBOX services, PlayFab, and Party that NetRumble is built on.

## Related topics

* [Getting started with MonoGame](../gdk-dev\pc-dev\tutorials\getting-started-with-monogame/gc-get-started-monogame.md)
* [XBOX MonoGame NetRumble releases](https://github.com/gaming-microsoft/monogame-rumble/releases)


