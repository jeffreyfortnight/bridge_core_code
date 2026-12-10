---
title: "Best Practices for Secure Game Communication for Microsoft Game Development Kit Titles"
description: "Implementation guidance for the best practices for secure communication in Microsoft Game Development Kit (GDK) titles."
kindex:
- security, networking
- encryption, authentication
- Xbox services, Secure Game Communication for Microsoft Game Development Kit Titles
- Xbox services, security
- Xbox services, networking
- Xbox services, encryption
- Xbox services, authentication
ms.topic: article
ms.localizationpriority: high
author: M-Stahl
ms.author: fschober
edited: 07/12/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Secure Game Communication for Microsoft Game Development Kit Titles

> [!NOTE]
> These best practices are provided as exemplary references and we do not guarantee or warrant that these will be sufficient to achieve your networking security goals, now or in the future. Make sure to assess your implementations independently.

The following table provides a summary of the best practice recommendations for implementing secure communication for GDK games:

| Communication Type | Best Practice | APIs
| --- | --- | --- |
| Web Request | HTTPS with user authentication through XSTS token | [xCurl](../features\console\networking\web-requests/intro-xcurl.md) |
| WebSocket (TCP) | Secure WebSocket (TLS) with user authentication through XSTS token | [libHttpClient](../features\console\networking\web-requests/http-networking.md) |
| Peer-to-Peer (UDP) | Secure Platform API for encryption and authentication | [PlayFab Party](../features\console\networking\game-mesh/playfab-party-intro-networking.md)
| Client/Server (UDP) | QUIC secure data transport protocol | [MsQuic](../features\console\networking\game-mesh/msquic-intro-networking.md)

For service library recommendations for XSTS authentication token parsing, refer to [Xbox services security tokens](../gdk-dev\intro/security.md).

## See also

[Best Practices for Secure Web Requests and WebSockets for Microsoft Game Development Kit (GDK) titles](./gc-secure-webrequest-impl.md)

[Best Practices for Secure Game Mesh Communication for Microsoft Game Development Kit (GDK) titles](./gc-secure-game-mesh-impl.md)


