---
title: "Game Security Best Practices"
description: "Best practices to increase overall game and player security."
kindex:
- security
ms.topic: article
ms.localizationpriority: high
author: M-Stahl
ms.author: fschober
edited: 07/12/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Game Security Best Practices

> [!NOTE]
> These best practices are provided as exemplary references and we do not guarantee or warrant that these will be sufficient to achieve your networking security goals, now or in the future. Make sure to assess your implementations independently.

In addition to secure communication, games should also consider overall design and development approaches outlined in the [Microsoft Security Development Lifecycle](https://www.microsoft.com/en-us/securityengineering/sdl/) to improve security. 

Specifically for games the following areas should be considered strongly.


## Protecting User Personally Identifiable Information (PII)

As a best practice, games should strongly limit the use of PII and only use secure communication between clients, servers, and services to protect this information. 

Any PII stored on a game service should be protected when stored. The best practice for protecting PII in databases is to enable local database encryption using AES256. This is available for most cloud and local database solutions. For an example of such a solution, see [Transparent Data Encryption (TDE) for SQL server and Azure](/sql/relational-databases/security/encryption/transparent-data-encryption?view=sql-server-2017). Encrypting specific database fields or entries is more complex, it requires great care to use the correct encryption and key management to prevent attacks.

To limit any potential exposure, PII access should always be limited, and unused data should be deleted securely.  

The Xbox certification process requires games to protect user personal identifiable information (PII), including the Xbox User Identifier (XUID). For further information on certification requirements refer to [XR-014: Player Data and Personal Information](https://developer.microsoft.com/en-us/games/xbox/partner/xr014). 


## Security Testing

In addition to secure design and implementation, testing is critical to ensure to security vulnerabilities are present in any protocol implementation, data parser or game/server flow.

Games should always reserve time during development to perform security testing of all network components and servers/services of a game. This should always be performed on a stable codebase and in addition to functional testing.

Our strong recommendation for security is that games should follow these security testing guidelines:

* Perform tests using invalid and malformed security/authentication data.  
  Game clients, servers and services should always be tested with invalid and malformed SSL certificates, XSTS tokens and any other authentication data (e.g. game authentication tokens). Mismatches of authentication data with client data should be included in these tests. 

* Perform tests for disconnect, out-of-order data, and packet drops.  
  Unexpected communication disconnects, packet drops, or out-of-order packets can lead to bad state and in the worst case allow a simple DoS attack against a game client or server. Out-of-order testing should be performed against any custom protocol or authentication flow. It is generally not needed for DTLS or HTTPS communication as the protocol ensures data sequence.

* Perform fuzz testing against protocol and payload data.  
Fuzz testing should be performed against game clients and servers as it can be highly effective to discover bugs in parsers and data allocation. Effective fuzz testing should be performed both on encrypted communication and directly on payload/service request data prior to encryption to guarantee test code coverage. For more information on fuzz testing refer to the [Microsoft Security Development Lifecycle](https://www.microsoft.com/en-us/securityengineering/sdl/).


## See also

[Microsoft Security Development Lifecycle](https://www.microsoft.com/en-us/securityengineering/sdl/)

[Microsoft OneFuzz](https://github.com/microsoft/onefuzz)