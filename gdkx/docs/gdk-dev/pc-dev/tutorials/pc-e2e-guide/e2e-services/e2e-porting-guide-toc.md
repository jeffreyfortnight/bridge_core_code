---
author: sdgmiller
title: "Overview of available services"
description: "Maps Steam features to Microsoft Game Development Kit (GDK) and Microsoft Azure PlayFab features"
ms.topic: article
edited: 10/21/2026
ms.date: '10/21/2026'
permissioned-type: public
---

# Overview of available services

Using Steam as the starting point, this guide maps Steam features to Microsoft Game Development Kit (GDK) and Microsoft Azure PlayFab features.  

The following table maps core Steam gaming features with similar features in the GDK and PlayFab ecosystems (collectively referred to as the *Xbox ecosystem*). Developers can use this table to find comparable services across platforms.

|**Steam features.**|**Xbox ecosystem: you'll use one or more of these related features.**|**Steam to Xbox ecosystem guide for these services.**|**Xbox, PC and Mobile requirements**|
| ----------| ----------| ------------------------------|------------------------------|
| &bull; [Steam Stats and Achievements](https://partner.steamgames.com/doc/features/achievements)<br/>| &bull; [Title-managed Achievements overview (GDK)](../services\player-data\achievements\title-managed/live-achievements-tm-overview.md)|[Achievements](./e2e-achievements.md)  |&bull; [XR-055: Achievements and Gamerscore](console-certification-requirements-and-tests.md#XR055)<br/>&bull; [XR-057: Unlocking Achievements](console-certification-requirements-and-tests.md#XR057)|
| &bull; [Steam Voice](https://partner.steamgames.com/doc/features/voice) | &bull; [Azure PlayFab Party overview](/gaming/playfab/features/multiplayer/networking/)|[Chat](./e2e-party-voice-chat.md) |&bull;[XR-015: Managing Player Communication](../store\policies\XR/XR015.md)|
| &bull; [Steam Cloud](https://partner.steamgames.com/doc/features/cloud) | &bull; [Cloud Storage](../gdk-dev\console-dev\overviews\file-system/storage.md)|[Cloud saves](./e2e-cloud-saves.md)|&bull;[XR-003: Title Quality for Submission ](console-certification-requirements-and-tests.md#XR003)<br/>&bull;[XR-052: User State and Title-Save Location, Roaming and Dependencies](console-certification-requirements-and-tests.md#XR052)|
| &bull; [Microtransactions](https://partner.steamgames.com/doc/features/microtransactions) | &bull; [GDK Commerce Systems](../store\commerce\getting-started/xstore-overview.md)|[In-game purchases](./e2e-in-game-purchases.md)  |  |
| &bull; [Steam Matchmaking & Lobbies](https://partner.steamgames.com/doc/features/multiplayer/matchmaking) |&bull; [Multiplayer Activity (MPA) feature overview](../services\multiplayer\mpa/live-mpa-overview.md)<br/>&bull; [Lobby invites (Microsoft Azure PlayFab)](/gaming/playfab/features/multiplayer/lobby/lobby-invites/) |[Invites](./e2e-invites.md)|&bull;[XR-015: Managing Player Communication ](console-certification-requirements-and-tests.md#XR015)<br/>&bull;[XR-045: XBOX network and Account Privileges](console-certification-requirements-and-tests.md#XR045)<br/>&bull;[XR-064: Joinable Game Sessions and Online Play](console-certification-requirements-and-tests.md#XR064)| 
| &bull; [Steam Leaderboards](https://partner.steamgames.com/doc/features/leaderboards) | &bull; [Azure PlayFab Leaderboards overview](/gaming/playfab/features/new-leaderboards-statistics/leaderboards/)| [Leaderboards](./e2e-leaderboards.md)|  |
| &bull; [Steam Matchmaking & Lobbies](https://partner.steamgames.com/doc/features/multiplayer/matchmaking) | &bull;[Azure PlayFab Lobby overview](/gaming/playfab/features/multiplayer/lobby/)<br/>&bull; [Multiplayer Activity (MPA) feature overview](../services\multiplayer\mpa/live-mpa-overview.md)|[Lobbies](./e2e-lobbies.md) |  |
| &bull; [Steam Matchmaking & Lobbies](https://partner.steamgames.com/doc/features/multiplayer/matchmaking) |&bull;[PlayFab Matchmaking](/gaming/playfab/features/multiplayer/matchmaking)|[Matchmaking](./e2e-matchmaking.md)|  |
| &bull; [Steam Multiplayer](https://partner.steamgames.com/doc/features/multiplayer) | &bull; [Multiplayer overview (GDK)](../services\multiplayer\overviews/live-multiplayer-intro.md)<br/>&bull; [Multiplayer with PlayFab](/gaming/playfab/features/multiplayer/mpintro) |[Multiplayer](./e2e-multiplayer.md)|&bull;[XR-064: Joinable Game Sessions and Online Play](console-certification-requirements-and-tests.md#XR064)<br/>&bull;[XR-067: Maintaining Recently Played With Interactions](console-certification-requirements-and-tests.md#XR067)|
| &bull; [Steam Networking](https://partner.steamgames.com/doc/features/multiuser/networking) | &bull; [Azure PlayFab Party overview](/gaming/playfab/features/multiplayer/networking/) |[Networking](./e2e-networking.md) |  |
| &bull; [Steam User Authentication and Ownership](https://partner.steamgames.com/doc/features/auth) | &bull; [User identity and XUser](../features\common\user/player-identity-xuser.md)|[Player sign in](./e2e-user-sign-in.md)|&bull; [XR-045: XBOX network and Account Privileges](console-certification-requirements-and-tests.md#XR045)<br/>&bull;[XR-047: User Profile Access](console-certification-requirements-and-tests.md#XR047)<br/>&bull;[XR-048: Profile Settings Usage](console-certification-requirements-and-tests.md#XR048)<br/>&bull;[XR-052: User State and Title-Save Location, Roaming and Dependencies](console-certification-requirements-and-tests.md#XR052)|
| &bull; [Steam Stats and Achievements](https://partner.steamgames.com/doc/features/achievements) | &bull; [Azure PlayFab Statistics overview](/gaming/playfab/features/new-leaderboards-statistics/statistics/)|[Player stats](./e2e-stats.md)|  |
| &bull; [Enhanced Rich Presence](https://partner.steamgames.com/doc/features/enhancedrichpresence) | &bull; [Rich Presence](../services\community\presence/live-presence-nav.md) |[Rich presence](./e2e-rich-presence.md) |&bull;[XR-045: XBOX network and Account Privileges](console-certification-requirements-and-tests.md#XR045)<br/>&bull;[XR-074: Loss of Connectivity to XBOX and Partner Services](console-certification-requirements-and-tests.md#XR074)|
| &bull; [Steam User Authentication and Ownership](https://partner.steamgames.com/doc/features/auth) | &bull; [Authenticating your service with the Microsoft Store APIs](../store\commerce\service-to-service/xstore-authenticating-your-service.md)|[Service-to-Service authentication](./e2e-s2s-authentication.md)| |
| &bull; [Workshops](https://partner.steamgames.com/doc/features/workshop)| &bull; [PlayFab User Generated Content](/gaming/playfab/features/economy-v2/ugc)|[User-generated content](./e2e-user-generated-content.md)|&bull;[XR-018: User-Generated Content](console-certification-requirements-and-tests.md#XR018)|

## See also  

[Porting Your PC Game to the Microsoft Game Development Kit and Xbox Services](https://www.youtube.com/watch?v=9FWCvEW77P0&t=7s)

This talk covers how to implement core GDK functionality on your PC game by using Xbox services for Achievements, Auth, and Xbox Connected Storage.  



