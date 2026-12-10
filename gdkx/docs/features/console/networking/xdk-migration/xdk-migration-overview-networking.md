---
author: M-Stahl
title: "Xbox One Software Development Kit migration overview"
description: "Describes the differences in the network stack between the Microsoft Game Development Kit (GDK) and the Xbox One Software Development Kit."
kindex: XDK migration overview
ms.author: fschober
ms.topic: article
edited: 07/28/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox One Software Development Kit migration overview

## API comparison

The following table summarizes the API space for networking that was available in the Xbox One Software Development Kit and provides the new API that has the same or similar functionality for the Microsoft Game Development Kit (GDK). For more information about each individual API for the Microsoft Game Development Kit (GDK), see its associated links.

| Feature | Xbox One Software Development Kit | GDK |
| --- | :---: | :---: |
| All-in-one solution<br>(network communication and in-game chat) | Xbox Integrated Multiplayer (XIM) and Azure PlayFab Party | [Azure PlayFab Party](../game-mesh/playfab-party-intro-networking.md) |
| Network connectivity | `Windows::Networking::Connectivity` | [XNetworkingGetConnectivityHint](../features\console\networking/initialization-connectivity-networking.md) |
| HTTP | `IXMLHttpRequest2` | [XCurl](../web-requests/intro-xcurl.md) or [WinHTTP](../web-requests/intro-winhttp.md) |
| WebSockets | `IMessageWebSocket` | [WinHTTP](../web-requests/http-networking.md) |
| Sockets |  Winsock | [Winsock](../game-mesh/winsock-intro-networking.md) |
| Socket security | Secure sockets and BCrypt | OpenSSL Datagram Transport Layer Security (DTLS) or Bcrypt DTLS [(Secure Game Communication)](../gdk-dev\game-principles\security\communication-security\communication-security-impl/gc-secure-communication-impl.md) |
| Port behavior | Network manifest | [Identical to Win32 Windows PC](../game-mesh/winsock-intro-networking.md) |
| LAN traversal | Secure sockets and Azure PlayFab Party | [Azure PlayFab Party](../game-mesh/playfab-party-intro-networking.md) |
| In-game chat | Game Chat 2 | [Game Chat 2](../services\multiplayer\chat\game-chat2/game-chat-2-intro.md) |


> [!NOTE]
> Winsock, Game Chat 2, BCrypt, and Azure PlayFab Party are all nearly identical in the Microsoft Game Development Kit (GDK) to their API surfaces in the Xbox One Software Development Kit. These portions of your code should likely be direct replacements.



