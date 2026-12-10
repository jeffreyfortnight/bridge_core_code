---
title: "Best Practices for Secure Game Mesh Communication for Microsoft Game Development Kit Titles"
description: "Implementation guidance for the best practices for secure game mesh communication in Microsoft Game Development Kit (GDK) titles."
kindex:
- security, networking, udp, client/server, p2p
- encryption, authentication
- Xbox services, Best Practices for Secure Game Mesh Communication for Microsoft Game Development Kit Titles
- Xbox services, security
- Xbox services, networking
- Xbox services, udp
- Xbox services, client/server
- Xbox services, p2p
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


# Best Practices for Secure Game Mesh Communication for Microsoft Game Development Kit Titles

> [!NOTE]
> These best practices are provided as exemplary references and we do not guarantee or warrant that these will be sufficient to achieve your networking security goals, now or in the future. Make sure to assess your implementations independently.

Best practices for implementing game mesh communication for Microsoft Game Development Kit (GDK) titles depends on the connection type used.


## Peer-to-peer Communication

To simplify title development, the Microsoft Game Development Kit (GDK) provides the PlayFab Party APIs as a simple solution to help secure & help authenticate peer-to-peer game mesh communication. The use of PlayFab Party transparently handles encryption and authentication and is strongly recommended for all peer-to-peer communication of Microsoft Game Development Kit (GDK) titles.

PlayFab Party is available on multiple platforms and can be used for cross-network communication with other supported platforms.

For detailed information, refer to: [PlayFab Party](../features\console\networking\game-mesh/playfab-party-intro-networking.md)


## Client/Server Communication

For client/server communication, Microsoft Game Development Kit (GDK) recommends the [MsQuic](../features\console\networking\game-mesh/msquic-intro-networking.md) protocol that automatically provides built-in security and encryption.  GDK versions of the MsQuic library are available along with a multitude of other platforms including Windows and Linux client and server build flavors.  While MsQuic encrypts the connection and authenticates the server through standard TLS certificate authentication mechanisms, you should still use XSTS token authentication in order to authenticate the client to the server.


### Custom Client/Server Communication

If you would like to build your own protocol for client/server communication, you should use DTLS for client/server communication with server TLS certificate authentication and client XSTS token authentication.

While it is feasible to implement DTLS through the GDK Bcrypt API, doing so is complex and requires a deep understanding of DTLS and can easily lead to protocol bugs that impact security. As a simpler solution, the recommended DTLS implementation should be performed using the [OpenSSL](https://openssl.org) library. This open-source library is actively maintained, available across multiple platforms, and reviewed extensively by the security community.

Titles should always ensure they integrate the latest publicly available version of the OpenSSL library at the initial release of a title. Post-release updates should also be considered if security vulnerabilities are disclosed that impact functionality used in a specific implementation. It should be considered best practice to always include the latest available OpenSSL minor version in any title update.

OpenSSL derivatives or other open-source libraries may provide similar DTLS implementation but are not maintained or reviewed at the same level as OpenSSL, which can result in vulnerabilities or functional incompatibilities. Security libraries that are not open source or reviewed by the security community should be avoided as they are significantly more likely to contain implementation or security issues.

As a minimal best practice, OpenSSL DTLS should be configured to limit server and title client to cipher settings to the `HIGH` option. This forces the use of only "high" encryption cipher suites. For the best level of security, only the following ciphers suites that include all of the following should be used:

* AES256
* GCM
* SHA256 or higher


This change greatly impacts the security level of the protocol implementation. The list of standard cipher suites of OpenSSL still contains weak cipher suites that can easily be vulnerable to attacks.

AES256-GCM is hardware accelerated on Xbox console hardware and on most modern CPUs to improve performace.


### Server Authentication

To provide enhanced protection, servers should be authenticated through DTLS using public SSL certificates that are grounded in a Certificate Authority (CA) recognized by the GDK and underlying platform. For a full list of supported CAs, refer to [Microsoft Trusted Root Participants](/security/trusted-root/participants-list).

As a best practice and to limit certificate management complexity, a wildcard certificate should be used across servers. For example, server domain names are of the pattern *\[region\]-\[serverID\].servers.mytitle.com* (e.g. *na-1230.servers.mytitle.com, eu-710.servers.mytitle.com*) and covered by a single wildcard certificate *\*.servers.mytitle.com*. This allows pre-installed certificates for dynamically allocated server instances.

MsQuic automatically utilizes the same authentication and verification paths as used for HTTPS web requests, and provides configuration APIs to specify your properly rooted server certificate.  For more information, see [server authentication in MsQuic](msquic-intro-networking.md#ClientServerAuthentication).


<a id="ClientAuthentication"></a>

### Client Authentication

To provide enhanced security, clients (like servers) should be authenticated through DTLS using public SSL certificates that are grounded in a Certificate Authority (CA) recognized by the GDK and underlying platform.

It is not considered best security practice to include a client certificate inside a title package.  Any included certificate cannot be bound to a specific user or title client instance. The lack of this binding prevents secure authentication through such a certificate.

The correct use of TLS certificates on a title client consists of two steps: issuing client certificates securely at runtime and validating client certificates securely. Both aspects can be achieved through a title service that performs authentication through XSTS authentication tokens and issues temporary client certificates after successful authentication.

The recommended implementation of this type of title service is as a RESTful service that requires XSTS token authentication. titles that use a custom, secure authentication token grounded in XSTS token authentication can also use this token for authentication. It is essential to perform authentication and use HTTPS for this service. Insecure communication (HTTP) or lack of authentication prevents secure authentication.

In its simplest implementation, this title service must implement two request types:

* **Request to issue client certificate**
  This request uses XSTS token information to issue a new client certificate. This certificate is based on a leaf SSL certificate for the title domain (*clients.mytitle.com*) that can create new certificates. The expiration time for any new client certificate should match the expiration time of the XSTS token, typically 4 hours.

  The client certificate name should include a unique, securely random client identity. As a best practice a secure random nonce string can be used (*l8n4ulxga3.clients.mytitle.com*). This string is visible to any client that initiates a DTLS handshake, therefore using PII or other client information (e.g. XUID or consoleID) for this string must be avoided.

  The service returns the new client certificate to the client for use and tracks the following information in an internal database: certificate name, certificate hash, expiration time, associated player XUID, device type. This information is needed for the query request. Information that exceeds expiration time should be removed from the database.

* **Request to validate client certificate(s)**
  This request allows servers to validate one or more certificates presented by clients. The request includes pairs of the secure random client identity from an SSL certificate and the expected user identity (XUID).

  The service response confirms each pair as valid or invalid based on the information from its internal database. Expired database entries should be considered invalid. The device type is used to further restrict certificate validity, specifically to block cross-device communication.


The creation flow for this simplest service implementation is as follows:

1. RESTful title client request to request new certificate

   `GET https://clientauth.mytitle.com/user([XUID])/create HTTP/1.1`
  `Authorization: XBL3.0 x=[XSTS token information]`

   Successful JSON service response:
  `{"Certificate":`
  `[{"Client ID Nonce":"l8n4ulxga3",`
  `"Expiration Time":"2021-07-04 12:00:00 UTC",`
  `"Certificate":"[base64 private certificate data"}]}`

2. Title client tracks the expiration time uses the provided certificate as a local client certificate for all DTLS connections. A new certificate is requested at or prior to expiration time.


The validation flow for this simplest service implementation is as follows:

1. Title server receives connection from title client that presents a new public SSL certificate for validation. As part of the connection flow the server has an expected remote user identity (XUID).

2. RESTful request to validate certificate
  This call should be restricted to servers only and not be publicly accessible to prevent probing of certificate information by attackers.

   `POST https://clientauth.mytitle.com/server/validate HTTP/1.1`
  JSON request body:
  `{"Certificate Request":`
  `[{"Certificate":"[base64 public certificate data",`
  `"Expected Client ID":"[expected XUID]"}]}`

    Successful JSON service response:
  `{"Certificate Response":`
  `[{"Result":"valid"}]}`

3. The title server only continues the connection to the title client if this validation is successful. Certificates from previous validation can be cached on the server until the expiration time.

For efficiency, the certificate validation can also be included in custom implementations of matchmaking/server startup flow. This integration depends on the matchmaking/server allocation service used: a custom allocation service can be extended to return the expected certificate name nonce or certificate hash and expected user XUIDs for a new title session.

For more detail on how to configure and validate these servers with MsQuic, see [client authentication in MsQuic](msquic-intro-networking.md#ClientServerAuthentication).

The above flow is also feasible to for peer-to-peer communication but requires great care to protect the certificate creation and validation requests against malicious behavior. Attacks that create duplicate certificates or probe certificate/user identity associations must be prevented. As a simpler solution, titles should consider PlayFab Party for secure peer-to-peer communication.

## Message Sequence Numbers

Game protocols often include message sequence numbers to detect missing or out-of-order UDP packets. For the best level of security, message sequence numbers should be included in the encrypted message payload. This ensures that an attacker is not able to observe and modify message sequence numbers, which could lead to packet modification, drop, and duplication attacks. Message sequence numbers should also not be predictable to further reduce the effectiveness of attacks. To achieve this, sequence numbers should be initialized with a secure random start value and then increase monothonically.

Platform random number generators like `rand()` or hash functions do not produce secure random numbers and can be predicted by attackers. Titles should use cryptographically secure APIs like `BCryptGenRandom` to create secure random numbers instead.

MsQuic automatically encrypts your entire data payload including any custom message sequence numbers.

## Client/Server Quality of Service (QoS)

Quality of Service UDP probes are common to determine the best datacenter/server location for a title client. While it would be preferrable to run such QoS probes through the same encrypted channel as title communication, these types of probes are typically independent of user identity and may even be performed prior to user sign-in. Therefore, the use of full authentication and encryption is not available.

The security impact of this limitation and use of unencrypted, unauthenticated QoS probes can be mitigated by following a set of best practices:

* QoS packet payload should never contain user, client, or server data.
  QoS packets should always be considered publicly accessible, and any payload should be randomized or static (e.g. zeroed) data.

* Payload data should not be parsed by client or server.
  A common attack against QoS packets is modification of payload data that is processed by client or server. To eliminate this attack vector, no payload data should be parsed by client or server. Only packet header information should be used to respond to a QoS request.
* The QoS parsing implementation should be tested and hardened against attacks.
  Our strong recommendation for security is that any QoS implementation, specifically parsing code and overall logic should be as simple as possible. Functional and fuzz testing is encouraged.

In addition to these best practices, QoS probes should always be handled by specific servers and not titleplay servers. This isolates the impact of any attack and reduces impact in case of DDoS attacks.


## See also

[PlayFab Party](../features\console\networking\game-mesh/playfab-party-intro-networking.md)

[MsQuic](../features\console\networking\game-mesh/msquic-intro-networking.md)

[OpenSSL](https://openssl.org)

[Xbox services security tokens](../gdk-dev\intro/security.md)


