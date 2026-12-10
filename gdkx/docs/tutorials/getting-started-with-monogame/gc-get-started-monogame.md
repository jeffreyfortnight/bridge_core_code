---
author: zachhooper
ms.author: zachhooper
title: "Get started with MonoGame for XBOX development"
description: "Describes how to build MonoGame games for XBOX on PC and XBOX Series X|S with the Microsoft Game Development Kit (GDK), XBOX GDK.NET, and the XBOX MonoGame NetRumble sample."
kindex:
- Getting started with MonoGame for XBOX development
- MonoGame, getting started for XBOX development
- MonoGame XBOX sample
- MonoGame XBOX NetRumble sample
- MonoGame, DirectX 12
- XBOX GDK.NET
- XBOX services, MonoGame
- XBOX services, MonoGame for XBOX development
- XBOX services, MonoGame multiplayer sample
- 'XBOX services, MonoGame development for XBOX: get started'
ms.topic: how-to
edited: 09/28/2026
ms.date: '09/28/2026'
permissioned-type: public
---

# Getting started with MonoGame

This article describes how to get started using MonoGame to build XBOX games with the Microsoft Game Development Kit (GDK). It explains the two routes MonoGame offers, the open **XBOX on PC** route through MonoGame's DirectX 12 target and the access-controlled **XBOX Series X|S** route through MonoGame's console repositories. It points you to **XBOX GDK.NET**, the managed projection of the GDK that removes hand-written interop from a C# title, and to **XBOX MonoGame NetRumble**, a complete multiplayer game that shows the whole stack working together.

MonoGame is one of several engines you can use with the GDK. For an overview of the engine options and how the GDK fits into each one, see [Microsoft Game Development Kit and game engines](../pc-e2e-guide/e2e-gdk-and-engines.md).

MonoGame is a code-first C# framework rather than an editor-based engine, so there is no plug-in to install into a tool. You reference NuGet packages, set one MSBuild property, and call the platform from C#. For the framework itself, see the [MonoGame documentation](https://docs.monogame.net/).

## The two routes to XBOX

MonoGame reaches XBOX two different ways, and the difference matters before you start.

| Aspect | XBOX on PC | XBOX Series X\|S |
|---|---|---|
| Engine source | MonoGame 3.8.5 from NuGet | MonoGame built from source, plus the MonoGame console repositories |
| Access | Open. No approval needed to build | Approval required. See [Get access to MonoGame for XBOX consoles](#get-access-to-monogame-for-xbox-consoles) |
| Target | `WindowsDX12` | The MonoGame XBOX targets |
| .NET runtime | CoreCLR | NativeAOT |
| Distribution | Microsoft Store and PC Game Pass | XBOX Series X\|S retail and Game Pass |

Both routes share the same native graphics backend, so the managed API surface your game codes against is the same on each. That is the practical reason a MonoGame title can target PC first and add console later without restructuring game code.

## XBOX on PC with the WindowsDX12 target

MonoGame 3.8.5, released July 15, 2026, added a DirectX 12 target for Windows called `WindowsDX12`. The MonoGame release announcement describes it as follows:

> The new Direct3D 12 implementation was created as a bounty for [XBOX] One and [XBOX] Series support. We have since modified and improved this to fit the new native backend. [...] Since this code is shared with [XBOX] it means less work for our maintainers and consistent results. [...] This gives us a new target platform on PC that is Microsoft GDK compatible and can be used in a release on the Microsoft Store or PC Game Pass.

For the full announcement, see [MonoGame 3.8.5 Release](https://monogame.net/blog/2026-07-15-3.8.5-release-2026/) on the MonoGame blog.

This is the open path. Anyone can install the packages and build a GDK-compatible Windows title without an NDA, a devkit, or a private repository. You still need a Partner Center product and an authorized sandbox before the online services resolve against a real title, which is the same requirement every engine has. See the [PC end-to-end guide](../pc-e2e-guide/e2e-overview.md).

To select the target, set the `MonoGamePlatform` property and reference the DirectX 12 runtime packages in your project file:

```xml
<PropertyGroup>
  <TargetFramework>net9.0-windows</TargetFramework>
  <MonoGamePlatform>WindowsDX12</MonoGamePlatform>
</PropertyGroup>

<ItemGroup>
  <PackageReference Include="MonoGame.Framework.Native" Version="3.8.5" />
  <PackageReference Include="MonoGame.Runtime.Windows.DX12" Version="3.8.5" />
  <PackageReference Include="MonoGame.Content.Builder.Task" Version="3.8.*" />
</ItemGroup>
```

`MonoGame.Framework.Native` is the shared managed framework introduced in 3.8.5, and `MonoGame.Runtime.Windows.DX12` supplies the DirectX 12 native backend. Note that `WindowsDX12` is a different target from the older `WindowsDX`, which is a Direct3D 9 backend and is not GDK compatible.

> [!NOTE]
> At the time of writing, the MonoGame [supported platforms](https://docs.monogame.net/articles/getting_started/platforms.html) page has not yet been updated for the `WindowsDX12` target. The release announcement is the authoritative description of it.

For background on the graphics API itself, see the [Direct3D 12 Programming Guide](../pc-e2e-guide/directx-12-programming-guide.md).

## Get access to MonoGame for XBOX consoles

MonoGame is free and open source on its public platforms, but the code that supports console platforms lives in private repositories that are restricted to authorized console developers. This is an NDA requirement from each console vendor, not a MonoGame policy, and the MonoGame Foundation cannot grant access on its own.

To get the MonoGame XBOX repositories:

1. Join the ID@XBOX program. See [Register for the ID@XBOX program](../pc-e2e-guide/e2e-register-id-at-xbox.md), or go to [Publish with XBOX](https://developer.microsoft.com/games/publish/).
1. Once you are active in the program, email `idsetup@xbox.com` and copy `console@monogame.net`, requesting XBOX developer verification for access to MonoGame for XBOX.
1. After Microsoft approves your development status, the MonoGame Foundation responds with further instructions.

For the authoritative version of this process, see [Console Access](https://docs.monogame.net/articles/console_access.html) in the MonoGame documentation.

Building for XBOX Series X|S additionally requires the Microsoft GDK with the XBOX extensions, an authorized devkit, and Visual Studio with the C++ workload. Complete the [devkit setup](../../../console-dev/dev-kits/setup/setting-up-your-devkit.md) first.

### Design for NativeAOT before you port

The console route compiles your whole managed program ahead of time. That is the single biggest behavioral difference from the PC route, and it is worth designing for early, because the constraints are not things you can retrofit cheaply.

MonoGame's own [Preparing for consoles](https://docs.monogame.net/articles/getting_started/preparing_for_consoles.html) guidance is the authoritative list. In short:

* **Runtime reflection is unsupported.** Anything reached only reflectively is removed by the compiler and crashes at run time unless it is explicitly rooted in a runtime directives file.
* **Runtime code generation and dynamic assembly loading are unsupported**, and are also forbidden by console manufacturers.
* **Third-party libraries must be AOT-compatible.** Reflection-based JSON and XML serializers are the most common source of incompatibility.
* **LINQ works but cannot be optimized**, and it generates garbage. The garbage collector is slower on console.
* **Treat saves and achievement writes as asynchronous.** Console system access is asynchronous.

You can test most of this on the desktop long before you have a devkit. Set `<PublishAot>true</PublishAot>` and run `dotnet publish`, or set `<EnableTrimAnalyzer>true</EnableTrimAnalyzer>` and rebuild, then resolve every warning.

XBOX MonoGame NetRumble shows what this looks like in practice. It roots the content pipeline's reflectively-deserialized types in a runtime directives file, and it replaced reflection-based JSON serialization with a source-generated serializer context so that every network request body is statically analyzable. The result is that no game assembly needs a blanket rooting, and the ahead-of-time compilation step produces no trim warnings from the sample's own code.

## XBOX GDK.NET

A MonoGame title is C#, but the GDK, XBOX services, PlayFab, and PlayFab Party ship as flat C APIs. Historically that meant every C# team wrote and maintained its own P/Invoke layer, including its own translation of the GDK's `XAsyncBlock` and callback model into something a C# developer can await.

**XBOX GDK.NET** removes that work. It is an idiomatic .NET projection of the GDK flat C API that exposes GDK concepts as modern C#: `Task`, `IDisposable`, events, exceptions, and `[Flags]` enums rather than raw interop. It is generated from the GDK headers, so it does not drift from the SDK it projects.

For MonoGame specifically, XBOX GDK.NET ships a `netstandard2.0` target alongside its `net8.0` and `net10.0` targets, which is what gives it reach into MonoGame and Mono based projects. It is Windows only and is pinned to a single GDK edition at a time.

XBOX MonoGame NetRumble is built on XBOX GDK.NET, and it is a useful demonstration of the benefit: the sample originally shipped a hand-written P/Invoke layer, and replacing it with XBOX GDK.NET changed no file in the game or simulation projects at all. The interop bridge that converted `XAsyncBlock` completions into tasks was deleted outright, because XBOX GDK.NET returns `Task` natively.

* **XBOX GDK.NET repository:** [microsoft/XBOX-GDK-dotnet](https://aka.ms/XBOXGDKDOTNET) - The managed projection of the GDK, XBOX services, PlayFab, and Party.
* **XBOX GDK.NET documentation:** A dedicated article is in progress and will be linked here when it publishes.

> [!NOTE]
> XBOX GDK.NET is not published on NuGet. Consuming projects reference it as a project reference from a local clone.

## XBOX MonoGame NetRumble

[XBOX MonoGame NetRumble](https://aka.ms/XBOXMonoGameSample) is a complete, playable MonoGame multiplayer game that shows the Microsoft GDK, XBOX services, and PlayFab working together in one running title, rather than as isolated per-API examples. It is a 2D top-down space shooter with a twenty-weapon arsenal, Party voice chat, invites from the guide, achievements, and a saved match history.

### What the sample covers

* **One title, not isolated snippets.** Sign-in, privileges, privacy, moderation, Party networking, voice, achievements, presence, and cloud save are wired into the place a shipping title would really call them, around an actual game loop.
* **One set of game sources builds twice.** The same C# compiles to CoreCLR on the desktop and NativeAOT for XBOX Series X|S, with no `#if` for either target in game code.
* **A swappable platform boundary.** Every platform capability is reached through a single `IPlatformProvider` interface. No `IntPtr`, `HRESULT`, `XUserHandle`, or SDK struct appears in any signature that crosses that line, so native errors arrive as a result type the game branches on.
* **A head start on certification.** Privilege checks, per-player mute, block and avoid enforcement, string verification before user-authored content is published, and player reporting are all implemented.

### How the tech fits together

The sample separates the game from the platform in a way that is worth copying:

```text
Program.cs                      Resolves the provider mode, then constructs the game
NetRumbleGame                   MonoGame Game: pumps the platform once per frame, owns the screen stack
IPlatformProvider               The only platform surface the game can see
  â”œâ”€â”€ ...GameCore               XBOX GDK.NET: identity, Party, privileges, privacy, moderation, achievements
  â””â”€â”€ ...PlayFab                Lobby discovery, the auth exchange, cloud save
MatchSession â†’ IMatchNetwork    Session, authoritative simulation, and the wire codec
LifecycleCoordinator            Suspend, resume, constrain, account change, durable commit
InviteRouter                    Buffers platform activations until identity and the front end are ready
```

Two design rules do most of the work. First, the game and simulation assemblies reference the interface assembly only, never a provider, so a whole platform implementation can be replaced underneath them. Second, every task a provider hands out and every event it raises resolves inside the single `Pump()` call that runs once per frame from `Game.Update`. That is why the gameplay, UI, and netcode code contain no locks and no dispatcher, and it is the invariant any replacement provider has to honor.

Multiplayer uses PlayFab Lobby for join-code session discovery and PlayFab Party as the match transport. Cloud save uses GDK connected storage (`XGameSave`), with a PlayFab user-data tier selectable at build time.

### What runs where

| Feature | XBOX on PC | XBOX Series X\|S |
|---|---|---|
| XBOX identity exchanged for PlayFab authentication | XBOX-linked | XBOX-linked |
| PlayFab Lobby discovery and Party transport | Yes | Yes |
| PlayFab Party voice and speech-to-text captions | Subject to XBOX policy | Subject to XBOX policy |
| XBOX privileges, privacy, string verification, reporting | Yes | Yes |
| XBOX friends, activity, invites, recent players | Yes | Yes |
| XBOX achievement reporting | Yes | Yes |
| Rich presence | Yes | Yes |
| Roaming cloud save | Connected storage (`XGameSave`) | Connected storage (`XGameSave`) |
| Lifecycle and controller detection | Focus and device detection | Suspend, resume, constrain, association detection |

### Get started

```powershell
git clone https://github.com/microsoft/XBOX-GDK-dotnet.git gdk-dotnet
git clone https://github.com/gaming-microsoft/monogame-rumble.git
cd monogame-rumble
dotnet build NetRumble.slnx /p:NoWarn=NU1603
dotnet run --project src\NetRumble.Game
```

XBOX GDK.NET must be cloned beside the sample in a folder named `gdk-dotnet`, because the sample reaches it by relative path rather than as a NuGet package. To put it elsewhere, set the `GdkNetRoot` property instead. With a GDK installed and an account available, that reaches the sign-in screen and then the menu with the signed-in gamertag.

The repository's own guides carry the detail: a platform abstraction guide covering the provider boundary and the invariants a provider must honor, and an XBOX console build guide covering the toolchain, the NativeAOT pipeline, packaging, and what remains unverified.

> [!IMPORTANT]
> The online flows run against the sample's own sandbox and title, which needs an XBOX publishing relationship and a test account from that sandbox. Join the [XBOX Developer Program](https://developer.microsoft.com/games/) to get access. Registration alone does not grant service access.

### What this is and what it isn't

* This is a source-only sample, not a product. It is MIT-licensed at the game layer. The GDK, PlayFab, Party, and XBOX GDK.NET dependencies still require their own installs and license acceptance, consistent with our other XBOX samples.

* There is no set update cadence for support or maintenance. We'll watch the repo, monitor issues, and iterate where it makes sense, but this isn't a commercial release. That said, we're excited to hear your feedback, and see any community PRs, as we evolve this together.

* It is not a certified title. Some assets, including controller glyphs and store logos, are placeholders rather than cert-compliant art.

## Supported versions

The GDK, MonoGame, and .NET versions are coupled more tightly here than on other engines, because the console target compiles the whole managed program ahead of time. These are the versions the sample is built and validated against.

| Component | XBOX on PC | XBOX Series X\|S |
|---|---|---|
| MonoGame | 3.8.5, from NuGet | 3.8.5, built from source with the console repositories |
| MonoGame target | `MonoGamePlatform` set to `WindowsDX12` | The MonoGame XBOX targets |
| NuGet packages | `MonoGame.Framework.Native`, `MonoGame.Runtime.Windows.DX12`, `MonoGame.Content.Builder.Task` | Project references to MonoGame source |
| Target framework | `net9.0-windows` | `net8.0` |
| .NET runtime | CoreCLR, JIT | NativeAOT |
| Microsoft GDK | Edition 260403 or later | Edition 260403 or later, with the XBOX extensions |
| Toolchain | .NET 9 SDK or later | Visual Studio 2026 (18.x) with the C++ workload, or Visual Studio 2022 with the v143 toolset |

Notes on these values:

* **GDK edition 260403 is a hard floor.** XBOX GDK.NET binds every Gaming Runtime entry point through `xgameruntime.thunks.dll`. Editions up to 260400 export fewer entry points than XBOX GDK.NET binds and fail at the first call to a missing name. XBOX GDK.NET itself is generated against and pinned to edition 260404.
* **MonoGame 3.8.5 requires .NET 9 or later.** See [Setting up your OS for development](https://docs.monogame.net/articles/getting_started/1_setting_up_your_os_for_development_windows.html) in the MonoGame documentation.
* **The console target framework is pinned to `net8.0` by the NativeAOT toolchain**, not by anything the game code needs. The desktop project is free to be `net9.0-windows`.
* **The XBOX extensions are a separate GDK component.** A plain GDK install builds the PC package only.

## Release notes

Per-release notes describe the new features, improvements, and fixes in each version, along with the MonoGame versions and GDK editions validated for that release.

* [XBOX MonoGame NetRumble Sample v0.1.0 Release](./release-notes/monogame-netrumble-release-notes-0-1-0.md)

For the complete history of releases, see [XBOX MonoGame NetRumble releases](https://github.com/gaming-microsoft/monogame-rumble/releases) on GitHub.

## Related topics

* [Microsoft Game Development Kit and game engines](../pc-e2e-guide/e2e-gdk-and-engines.md)
* [PC end-to-end guide overview](../pc-e2e-guide/e2e-overview.md)
* [Direct3D 12 Programming Guide](../pc-e2e-guide/directx-12-programming-guide.md)
* [MonoGame documentation](https://docs.monogame.net/)
* [MonoGame console access](https://docs.monogame.net/articles/console_access.html)
* [MonoGame content pipeline](https://docs.monogame.net/articles/getting_started/content_pipeline/index.html)
* [MonoGame: preparing for consoles](https://docs.monogame.net/articles/getting_started/preparing_for_consoles.html)


