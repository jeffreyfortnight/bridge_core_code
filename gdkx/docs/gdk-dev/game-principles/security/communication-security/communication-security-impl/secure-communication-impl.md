---
title: "Implementing the Best Practices for Secure Game Communication"
description: "Implementing the Best practices for secure game communcation."
kindex:
- security, networking
- encryption, authentication
ms.topic: article
ms.localizationpriority: high
author: M-Stahl
ms.author: fschober
edited: 07/12/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Implementing the Best Practices for Secure Game Communication

> [!NOTE]
> These best practices are provided as exemplary references and we do not guarantee or warrant that these will be sufficient to achieve your networking security goals, now or in the future. Make sure to assess your implementations independently.

For implementation purposes, game communication falls into three categories:

1. Web Requests  
   Secured HTTP communication with cloud services.
2. WebSockets  
   Message or stream-based communication with cloud services using TCP.
3. Game Mesh  
   Low latency/low jitter real-time UDP game data communication with game peers and dedicated servers.
   
The best practices for implementing secure communication are dependent on which type of communication is used by a game. In most cases multiple communication types are used within a game, either in parallel or over time. Securing all communication is critical for securing game communication.

## Samples

Many of the best practices detailed throughout this document are also demonstrated in various Xbox GDK samples.

The following samples are available:
 * **NetworkingSecurityOpenSSL**
    * Demonstrates using self-signed certificates* to encrypt client to client communication using OpenSSL & DTLS.
    * This sample can also be used as a reference point for client to server communication best practices where a Windows server is in use.
 * **NetworkingSecurityOpenSSL_Linux**
    * Demonstrates using self-signed certificates* to encrypt client to a Linux server communication using OpenSSL & DTLS.
 * **GameService**
    * Demonstrates communication & authentication checks between a client and a web service following the best practices.
 * **SimpleWinHttp**
    * Demonstrates HTTPS client calls with XSTS token authentication using xCurl.

\* This is not production ready. For production ready code, your title should encrypt using key material provided by a key service.

**`NOTICE: These samples are provided as exemplary references only. We do not guarantee or warrant that these will be sufficient to achieve your networking security goals, now or in the future. Make sure to assess your implementations independently. `**

## Web Requests and WebSockets

To help secure Web Requests and WebSocket communication, games are strongly encouraged to use HTTPS or WSS (TCP) protocols instead of HTTP or TCP communication.

HTTPS and WSS should be configured to only allow TLS 1.2 or 1.3 due to known vulnerabilities and attacks in earlier protocol versions. 

Our strong recommendation for security is that service/server authentication should only use SSL certificates that are rooted in known Certificate Authorities and recognized by the operating system automatically. Self-signed certificates should only be used for development purposes as use of such certificates does not have a valid trust chain. This can allow attackers to mint certificates for game services/servers and perform man-in-the-middle attacks.

Client authentication should always be required for all user-specific service/server communication. Initial authentication should always be performed through a platform authentication token. 

When handling a single game platform, it is simplest to use the platform authentication token directly with game services/servers. When handling multiple game platforms, it can be simpler to use a game service authentication token that is issued by a log-in service after the platform authentication token has been validated. 

The same flow can be used to issue a temporary client SSL certificate for authentication. Client SSL certificates should always have short expiration times to avoid potential reuse by attackers. Client certificates should never be hardcoded into a game client as this simplifies attacks drastically.


## Game Mesh (UDP)

To help secure UDP game mesh communication, games are strongly encouraged to use the DTLS protocol with client and server authentication through platform authentication tokens. 

The DTLS protocol is defined in an [RFC 6347](https://datatracker.ietf.org/doc/html/rfc6347) and is available on all major platforms. It provides the same security level as TLS used for HTTP/WebSocket connections.

Games should avoid implementing a custom protocol for secure UDP communication. While this approach may be feasible, it requires careful design, security reviews and great care during implementation. Therefore, it is drastically more complex than using a publicly defined and reviewed protocol which is currently considered by many to be an industry standard level of security. Without extensive external review, a custom protocol can also include subtle flaws that are only detected after they are exploited by attackers. 

In addition to protecting communication, it is also essential to authenticate all game clients and servers. This protects against impersonation and man-in-the-middle attacks. For the best level of protection, communication with unauthenticated game clients or servers should always be rejected.

DTLS performs authentication through SSL certificates. This method can also be used for game server and client authentication. 

### Server Authentication

To help provide the best level of security, game server SSL certificate should be grounded in a Certificate Authority (CA) recognized by the underlying platform. This allows game clients to use platform validation and the presence of a valid, grounded SSL certificate as an authentication step. When the domain name of the server and SSL certificate match, the server can be considered authenticated.

As a best practice and to limit certificate management complexity, wildcard certificates (*\*.servers.mygame.com*) can be used to reduce the number of certificates. This also allows pre-installed certificates for dynamically allocated server instances.

In some cases, it may not be possible or desirable to issue a domain name to a server. For these cases, SSL certificates that are grounded in a CA and include the IP address of the server (*us-west-40-77-191-149.servers.mygame.com*) can be used. The IP address in the SSL certificate name can be validated by game client logic against the IP address the server uses. This provides similar protections to direct domain name validation but requires great care when overriding SSL certificate validation to achieve this. 

### Client Authentication

Authentication of clients through SSL certificates with DTLS requires additional considerations as game clients are dynamic and do not have domain names. The best practice approach is to use a game service that creates temporary SSL certificates grounded in a CA for game clients after validating a platform authentication token for the client.

Client SSL certificates created by this service should be bound to a user or deviceID and use this information in the certificate identity (*device23567007.clients.mygame.com*). This information can then be validated by a game client. Validation can occur based on the certificate information or through a game service that provides a secure lookup for user and device information based on certificate identity.

Client certificates should always be issued for a short time duration to help protect against reuse or duplication by attackers.

Self-signed certificates for servers and clients should be avoided outside of development environments as they can also be created by attackers and allow connections to malicious servers, impersonation, and man-in-the-middle attacks.


## See also

[Implementing Secure Communication for Microsoft Game Development Kit (GDK)](./secure-communication-impl.md)

[Microsoft Security Development Lifecycle (SDL)](https://www.microsoft.com/en-us/securityengineering/sdl/)

