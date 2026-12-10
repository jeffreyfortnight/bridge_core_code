---
title: "Best Practices for Secure Communication Samples for Microsoft Game Development Kit Titles"
description: "Samples showing secure communication implementation for Microsoft Game Development Kit (GDK) titles."
kindex:
- Best Practices for Secure Communication Samples for Microsoft Game Development Kit Titles
- security, networking, web request, websocket
- encryption, authentication
- Xbox services, Best Practices for Secure Communication Samples for Microsoft Game Development Kit Titles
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
ms.author: fschober
edited: 05/13/2024
ms.date: '08/01/2022'
permissioned-type: private
---



# Best Practices for Secure Communication Samples for Microsoft Game Development Kit Titles

The best practices for secure game communication are demonstrated throughout Xbox GDK networking and Xbox services samples.

For specific samples illustrating secure protocol best practices refer to:

 * *NetworkingSecurityOpenSSL*  
   Demonstrates using self-signed certificates* to encrypt client to client communication using OpenSSL & DTLS.
   This sample can also be used as a reference point for client to server communication best practices where a Windows server is in use.

 * *NetworkingSecurityOpenSSL_Linux*  
   Demonstrates using self-signed certificates* to encrypt client to a Linux server communication using OpenSSL & DTLS.

 * *GameService*  
   Demonstrates communication & authentication checks between a client and a web service following the best practices.

 * *SimpleWinHttp*  
   Demonstrates HTTPS client calls with XSTS token authentication using xCurl.

**NOTE:** The above samples are not production ready. For production ready code, your title should encrypt using key material provided by a key service and harden client and service implementation.

**`NOTICE: These samples are provided as exemplary references only. We do not guarantee or warrant that these will be sufficient to achieve your networking security goals, now or in the future. Make sure to assess your implementations independently. `**


## See also

[GameService sample](https://developer.microsoft.com/en-us/games/xbox/docs/gdk/gdk-samples-list)