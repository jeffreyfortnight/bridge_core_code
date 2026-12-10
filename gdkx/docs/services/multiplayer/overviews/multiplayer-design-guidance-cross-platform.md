---
author: M-Stahl
title: "Cross-platform multiplayer design guidance"
description: "Cross-platform multiplayer design guidance."
kindex:
- Cross-platform multiplayer design guidance
- design guidance, Cross-platform multiplayer
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Cross-platform multiplayer design guidance

This topic describes how you can use and combine our services for cross-platform title development.

To provide you with maximum design control, we made our multiplayer components and services flexible enough so that they can be used as a full suite solution or combined with your studio's custom implementation/other middleware solution.

If you are developing specifically for Xbox and PC titles, see [Xbox and PC multiplayer design guidance](./multiplayer-design-guidance-xbox-pc-gdk.md) instead.

## Currently supported platforms

* Android
* iOS
* PlayStation&#174;
* Steam
* Xbox
* Windows PC

We are constantly improving our technologies and services to meet the needs of developers. We love to hear from you, so give us your feedback on [Xbox developer forum](https://forums.xboxlive.com/).

"PlayStation" is a registered trademark or trademark of Sony Interactive Entertainment Inc.

## Multiplayer server-client design

In a server-client design, authoritative game logic is hosted in the server. 

Image below shows how our services work together to create a multiplayer game session using the server-client architecture.

![Microsoft multiplayer services for cross-platform server-client architecture](multiplayer-cross-platform-server-client-simplified.png)

## Multiplayer client-host design

In a client-host design, clients act as hosts. This means clients can provide authoritative game logic and game states management. 

When developing games using this design, you can use Party to enable chat and data communication by allowing clients to automatically connect to one another through a transparent, low-latency cloud relay. 

You can view this as a peer-to-peer architecture but has a relay for communication. The use of a transparent, low-latency relay avoids IP leaks and other related security concerns that are associated with traditional peer-to-peer implementation and therefore, improves online safety for your players.

Image below shows how our services work together to create a multiplayer game session using the client-host design.

![Microsoft multiplayer services for cross-platform client-host architecture](multiplayer-cross-platform-client-host-simplified.png)

## How to combine solutions for cross-platform titles

Table below shows a couple different combinations and technologies you can use to create your desired multiplayer experience.

> [!NOTE]
> Xbox social experiences around invites, joins, and recent players is a Xbox requirement (XR) for Xbox and PC for Windows titles only.

| Various combinations | Networking    |Voice and text chat  | Session  | Matchmaking       | Invites/join (Needed for Xbox/PC titles only)                     |
|----------------------|---------------|---------------------|----------|-------------------|-----------------------------------|
| 1 |PlayFab Party  | PlayFab Party       | Custom solution             | PlayFab Matchmaking | Multiplayer Activity (MPA) 20.06+|
| 2 |Custom solution| PlayFab Party       | Custom solution             | PlayFab Matchmaking | MPA 20.06+         |
| 3 |PlayFab Party  | Custom solution     | Custom solution             | PlayFab Matchmaking | MPA 20.06+         |
| 4 |PlayFab Party  | PlayFab Party       | Custom solution             | PlayFab Matchmaking | MPA 20.06+         |
| 5 |Custom solution| Custom solution     | Custom solution             | Custom solution     | MPA 20.06+         |
| 6 |Custom solution| PlayFab Party       | Custom solution             | Custom solution     | MPA 20.06+         |
| 7 |PlayFab Party| PlayFab Party       | PlayFab Lobby (via PlayFab Multiplayer SDK)           | PlayFab Matchmaking (via PlayFab Multiplayer SDK)     | PlayFab Lobby (via PlayFab Multiplayer SDK)      |

Key: **Custom solution** means you are using an in-house implementation or other non-Microsoft middleware solutions.

## See also

* [Multiplayer overview](multiplayer-intro.md)
* [Xbox and PC multiplayer design guidance](./multiplayer-design-guidance-xbox-pc-gdk.md)
* [Multiplayer concepts overview](../concepts/live-multiplayer-concepts-nav.md)
* [Common multiplayer scenarios](./live-common-multiplayer-scenarios.md)


