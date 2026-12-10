---
title: "Communication Security Best Practices"
description: "Overview of communication security best practices for games."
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

# Best Practices for Securing Game Communication

> [!NOTE]
> These best practices are provided as exemplary references and we do not guarantee or warrant that these will be sufficient to achieve your networking security goals, now or in the future. Make sure to assess your implementations independently.

Securing all network communication, regardless of channel or content, is a relatively simple, but critical aspect to improving game security overall. Protecting network communication limits the attack vectors against game logic, services, and user data.

To secure network communication three properties must be satisfied: confidentiality, integrity, and authentication. These properties are critical and failing to satisfy one property will lead to insecure communication. 

For example, confidential communication with integrity protections but without authentication allow an attacker to impersonate a user, device, or service. This renders all other protections ineffective. Likewise, securing only part of a message or communication flow renders protections ineffective.

### Confidentiality
The goal of confidentiality is to help protect communication from external observation and limit visibility only to the participating communication partners. In modern networks this is achieved through message encryption using secure cryptographic algorithms and ciphers.
The selection of the cryptographic algorithm and cipher is essential for confidentiality. Only strongly encrypted messages guarantee that they can only be created/read by communication partners that have access to associated encryption/decryption keys (or symmetric key). Key sharing is therefore also an important aspect that is tightly coupled with authentication.
 
An additional aspect of confidentiality that can impact players is the confidentiality of a player's IP address. To prevent visibility of a player's IP address, communication can be routed through dedicated servers or communication relays. Exposing IP addresses of players allows direct attacks, like DDoS attacks. It is essential that all communication follows this pattern as a single direct communication channel, for example direct voice chat connections, can reveal a player's IP address.

### Integrity
The goal of integrity is to detect any manipulation of communication data during transmission. In modern networks this is achieved through secure hashing of messages and the use of message sequence numbers or timestamps.

Secure hashing creates a digest of a message similar to a checksum that allows detection of any message changes. Message sequence numbers or timestamps ensure that messages cannot be easily duplicated and resent by attackers.

It is important to note that confidentiality through encryption typically does not provide integrity protection. Attacks have shown that it is possible to manipulate even strongly encrypted messages without detection.

In addition to message integrity games should also consider logic integrity of communication that validates if received messages or service requests are valid in the current game state. This validation greatly depends on the game or service type. A simple example is validation of player speed: messages that indicate player speed that exceeds game limits are not accepted but silently discarded.

### Authentication
The goal of authentication is to securely validate the identity of communication partners and ensure that no impersonation of any communication partner occurs. In modern networks this is achieved through publicly verifiable certificates for services, and platform authentication tokens for clients.

As best practice for games, authentication should always be required for all communication partners. This approach provides maximum protections for players. For public read-only information (e.g., configuration data or message of the day) it can be valid to only authenticate the originating game services/servers. However, games that do this need to take great care that this approach is not accidentally used for other cases.

Game clients using a game platform should always use secure platform authentication tokens that attest their identity. The use of hard-coded secrets in game clients is insufficient for authentication as attackers can guess or obtain these secrets.

Some games may also desire to use game service/account tokens instead of game platform authentication tokens. This flow is secure if game service/account tokens follow secure authentication token guidelines and are granted after the platform token has been validated.

More general information on confidentiality, integrity, and authentication is available in the SDL.

## See also

[Microsoft Security Development Lifecycle (SDL)](https://www.microsoft.com/en-us/securityengineering/sdl/)