---
title: "Best Practices for Secure Web Requests and WebSockets for Microsoft Game Development Kit Titles"
description: "Guidance to implement the best practices for secure web requests and WebSocket communication in Microsoft Game Development Kit (GDK) titles."
kindex:
- Best Practices for Secure Web Requests and WebSockets for Microsoft Game Development Kit Titles
- security, networking, web request, websocket
- encryption, authentication
- Xbox services, Best Practices for Secure Web Requests and WebSockets for Microsoft Game Development Kit Titles
- Xbox services, best practices
- Xbox services, security
- Xbox services, networking
- Xbox services, web request
- Xbox services, websocket
- Xbox services, encryption
- Xbox services, authentication
ms.topic: article
ms.localizationpriority: high
author: M-Stahl
ms.author: jameslen
edited: 03/25/2026
ms.date: 4/15/2026
permissioned-type: private
---

# Best Practices for Secure Web Requests and WebSockets for Microsoft Game Development Kit Titles

> [!NOTE]
> These best practices are provided as exemplary references and we don't guarantee or warrant that they'll be sufficient to achieve your networking security goals, now or in the future. Make sure to assess your implementations independently.

### Xbox Service Communication

The recommended API for Xbox Services communication is the Xbox Services API (XSAPI). 

This client redistributable library, provided by Microsoft as part of the Microsoft Game Development Kit (GDK) will follow all recommended security practices. On the Microsoft Game Development Kit (GDK) XSAPI is built on the platform HTTP and WebSocket APIs. XSAPI is also available across a wide variety of devices and platforms.

For more information, see [Getting started with Xbox Services APIs](../services\fundamentals\xbox-services-api/live-gs-xbl-apis.md)

### PlayFab Service Communication

The recommended API for PlayFab Services is the PlayFab XplatCPP GDK library. 

This client redistributable library, provided by Microsoft, will follow all recommended security practices, including authentication. On the Microsoft Game Development Kit (GDK) the PlayFab XplatCPP SDK is built on the platform HTTP and WebSocket APIs. The PlayFab XplatCPP SDK is also available across a wide variety of devices and platforms [XPlatCPP SDK](/gaming/playfab/sdks/playfab-sdk-intro).

For more information, see [Private Azure PlayFab GDK library](https://github.com/PlayFab/xplatcppsdk-private-gdk)

### General Web Service Communication

Common APIs for general purpose web requests include XCurl, libHttpClient, and WinHTTP on GDK based platforms.

These APIs provided as part of the Microsoft Game Development Kit (GDK) and Microsoft actively tests and supports them to ensure ongoing security maintenance and hardening over time. XCurl automatically enforces complete SSL certificate validation. libHttpClient should be used primarily for WebSocket communication and titles should ensure the use of HTTPS or WSS for all connections. HTTPS and WSS should be configured to only allow TLS 1.2 or 1.3 due to known vulnerabilities and attacks in earlier protocol versions. 

For more information, see [Web Requests Overview](../features\console\networking\web-requests/http-networking.md)

Titles must avoid the use of other, general purpose, third party HTTP or WebSocket client libraries. To enhance security and avoid abuse the Microsoft Game Development Kit (GDK) has reduced API access to the system certificate store and title sandboxing also limits access to the system certificate store. Xbox consoles limit certificate store operations to read-only operations. This results in third party libraries being inherently less secure than the provided platform APIs. 


## Web Service Authentication

For enhanced protection, Web Services should always be authenticated using public SSL certificates that are grounded in a Certificate Authority (CA) recognized by the underlying platform. For a full list of supported CAs in the Microsoft Game Development Kit (GDK), refer to [Microsoft Trusted Root Participants](/security/trusted-root/participants-list).

During default operation WinHTTP/XCurl automatically validates certificates. The use of self-signed certificates or certificates from unsupported CAs result in authentication errors within WinHTTP/XCurl. During development it can be valid to override these errors or reduce certificate checks to support local service deployment. However, great care should be taken to not include these changes in the release version of a title.

For more information on certificate handling within WinHTTP/XCurl, see [Web Requests Overview](../features\console\networking\web-requests/http-networking.md). 

## HTTP Stack Best Practices

If your title uses WinHTTP or another HTTP stack directly instead of xCurl, make the security integration explicit. xCurl applies several defaults automatically that other stacks usually don't.

### Certificate validation and trust

- Validate the full certificate chain.
- Validate the server hostname, not just the issuer.
- Decide whether the stack relies on the platform trust model or on a separately managed trust bundle.

When you use debugging tools such as Fiddler, loading a debug root certificate is an explicit action in your stack.

### Proxy configuration

- Discover the system proxy configuration when appropriate.
- Pass proxy settings into the HTTP library explicitly.
- Test both direct and proxied traffic, especially for local debugging setups.

For debugging workflows on Xbox, including proxy settings and proxy-certificate handling for non-Schannel stacks, see [Debugging custom HTTP stacks](../features\console\networking\web-requests/debugging-custom-http-stacks.md).

### Secure defaults

Review defaults that are easy to leave in an unsafe or inconsistent state:

- Connect and request timeouts
- Redirect handling
- Request and response size limits
- HTTP version behavior, including HTTP/2 assumptions
- Logging and telemetry redaction for headers, tokens, and URLs

### Recommended checklist

- Confirm that production traffic uses HTTPS or WSS.
- Verify certificate-chain and hostname validation in release builds.
- Decide and document the trust model.
- Support proxy discovery and explicit proxy configuration where debugging workflows depend on it.
- Test certificate failures, proxy failures, and timeout behavior deliberately instead of only testing the happy path.


## Client Authentication

For enhanced protection, Microsoft Game Development Kit (GDK) clients should always be authenticated using the XSTS authentication token. Xbox services create this authentication token and provide user, client, and privilege claims. Clients can use XSTS authentication tokens for service calls to title services and where they can be securely validated.

XSTS authentication is used for Xbox Service calls and title services are encouraged to use the same pattern for authentication through the authentication HTTP request header. XSTS authentication claims are configured as part of title and service configuration in Partner Center.

Titles should avoid using user, client, or privilege information without validation through XSTS token claims. Transmitting such information from the title client directly can allow an attacker to modify data, allowing impersonation or altering access rights. For example, user identity should always be validated through the XSTS token and not sent only through URL or request body.

Title services can also use custom title/publisher service authentication tokens for authenticating user and client identity. These authentication tokens can simplify title service development across different platforms with different platform authentication tokens.
 
All title/publisher service authentication tokens should always be based on an initial XSTS token authentication flow to provide enhanced protection. This ensures that all user, client, and privilege information are validated by Xbox services. As a best practice, title/publisher authentication tokens should follow the encrypted JWT format and expiration time used by XSTS tokens. 

For detailed information on XSTS token configuration, client use, and server parsing, refer to [Xbox services authentication](../services\fundamentals\s2s-auth-calls\service-authentication/live-service-authentication-nav.md). The GameService sample also provides a sample implementation of XSTS token validation.


## Algorithm Configuration for Web Services

In addition to a secure connection flow and authentication, clients and web services should also limit the algorithms available for TLS connectivity. This protects against use of older, insecure algorithms that allow attackers to decrypt and/or alter communication. 

For the best level of protection, TLS connections should be limited to the following options:

 * AES256 or stronger
 * CBC or GCM ciphers
 * SHA256 or stronger
 
 
The resulting list of algorithms and ciphers is supported on all major platforms and shouldn't cause compatibility issues for connectivity. AES256 is also hardware accelerated on most modern CPUs to improve performance. Other algorithm or cipher configurations have shown vulnerabilities and should be considered insecure then.

For more certificate protections, the use of SHA256 (or higher) is enforced by WinHTTP/XCurl for all SSL certificates, including self-signed certificates. This enforcement is due to known vulnerabilities with SHA1. For more information, see [Windows Enforcement of SHA1 Certificates](https://social.technet.microsoft.com/wiki/contents/articles/32288.windows-enforcement-of-sha1-certificates.aspx).


### SSL Certificate Generation

SSL certificates should always be based on a secure root certificate. In the context of Microsoft Game Development Kit (GDK) titles this can be:

 * Certificate Authority (CA)  
   This is a CA that's chained to a participant in the [Microsoft Trusted Root Program](/security/trusted-root/participants-list). CAs in this program don't have to be configured for a Microsoft Game Development Kit (GDK) title.

 * Certificates based on a Microsoft CA  
   This includes Azure certificates used in Azure Virtual Machines and Services.

 Both free & paid options for generating new SSL certificates exist and titles should choose the option that's appropriate.


## See also

[Web Requests Overview](../features\console\networking\web-requests/http-networking.md)

[Xbox services authentication](../services\fundamentals\s2s-auth-calls\service-authentication/live-service-authentication-nav.md)




