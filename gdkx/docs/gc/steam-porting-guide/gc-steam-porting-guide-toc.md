---
author: sdgmiller
title: "Steam porting guide (contents)"
description: "Provides an overview about how to port common Steam API calls to Xbox services."
kindex:
- Steam porting guide
- Xbox services, Steam porting guide
- Xbox services, Steamworks API
ms.author: jahiggin
ms.topic: conceptual
edited: 04/29/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# Steam porting guide

## Overview

This guide is intended to help developers who have successfully published a Windows PC game on Steam with the Steamworks API to port that game's features to their equivalents in the Microsoft Game Development Kit (GDK). This guide is structured on a feature-by-feature basis with  Steam as the starting point. For convenience, developers can quickly find the Microsoft Game Development Kit (GDK) analog to a specific Steamworks API feature (if it exists). 

While not currently covered in this guide, the following Steam features can be implemented in your Xbox game by using [Azure PlayFab](https://playfab.com/).

* For games that are using Steam Workshop for user-generated content, see [PlayFab User Generated Content (UGC)](https://learn.microsoft.com/gaming/playfab/features/commerce/ugc/).
* For games that are using Steam P2P for multiplayer sessions, see [PlayFab Party Overview](https://learn.microsoft.com/gaming/playfab/features/multiplayer/networking/).

## In this guide

### Conceptual differences between the Microsoft Game Development Kit (GDK) and Steamworks
[Conceptual differences between the GDK and Steamworks](./conceptual-differences.md)

### Initialization and setup
[Initializing the GDK](./initializing-the-gdk.md)

### Features
[User authentication and ownership](./features/user-authentication-and-ownership.md)

[Cloud storage](./features/steam-cloud.md)

[Stats and achievements](./features/stats-and-achievements.md)

[Leaderboards](./features/steam-leaderboards.md)

### Feature discrepancies between the two SDKs (GDK and Steamworks)
[GDK features not in Steamworks](../gdk-dev\pc-dev\tutorials\pc-e2e-guide\e2e-services/e2e-gdk-features-not-in-steamworks.md)


