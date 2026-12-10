---
author: bbowman
title: "Streaming page (Dev Home)"
description: "Provides access to various settings for game streaming with a development console."
kindex:
- Streaming page (Dev Home)
- Dev Home, Streaming page
- Streaming page, Dev Home
ms.author: bbowman
ms.topic: article
edited: 04/25/2024
ms.date: '04/25/2024'
permissioned-type: private
---

# Streaming page (Dev Home)
  
The Streaming page of Developer Home (Dev Home), shown in the following screenshot, provides access to various settings related to game streaming for a development console.  

![A screenshot of Dev Home that shows the Streaming page](game-streaming-console-streaming-off.png)  
  
The Streaming page contains the following panes.  

   * [Stream Configuration](#ID4EEB)  
       * [Direct Connect](#ID4E4B)  
       * [Remote Play](#ID4EHC)  
   * [Overrides](#ID4EQB)  


<a id="ID4EEB"></a>

## Stream Configuration

The streaming configuration controls various aspects of the stream such as the resolution or bitrate. The streaming configuration for direct connect can be modified via the **Streaming Configuration** dropdown menu which contains a couple base configurations.

> [!NOTE]
> The settings here can also be controlled through the command line. Please see [Manage game streaming (xbgamestream.exe)](../commandlinetools/xbgamestream.md) for more information.

<a id="ID4E4B"></a>

### Direct Connect

The configuration options in the **Direct Connect** section control whether or not the development console is actively listening for local (IP address based) game streaming connection requests. Because this connection type allows anyone that knows the console's IP address to connect, as a security consideration it is necessary to put the console in 'listening' mode each time the console reboots to use this feature.

> [!NOTE]
> The [Web Content Test Application (CTA) overview](../features\common\game-streaming/game-streaming-web-content-test-application.md) cannot connect directly via IP address due to browser security policy.

<a id="ID4EHC"></a>

### Remote Connect

The configuration options in the **Remote Connect** section control whether or not each user on the the development console can be used for remote game streaming connections. These connections require the same user to be signed into the [Web Content Test Application (CTA) overview](../features\common\game-streaming/game-streaming-web-content-test-application.md) and that the console be connected to the internet. This feature is the developer equivalent of [configuring a retail console for remote play](https://support.xbox.com/en-US/help/games-apps/game-setup-and-play/how-to-set-up-remote-play).

<a id="ID4EQB"></a>

## Overrides

Overrides can be viewed and configured in the **Streaming** tab using the **Stream Configuration Overrides** panel in the bottom right (or by the xbgamestream tool).

For more information on overrides check out [Manage game streaming (xbgamestream.exe)](../commandlinetools/xbgamestream.md) and [Setting up your Xbox Development Kit for streaming](../../../features/common/game-streaming/game-streaming-setup-xbox-developer-kit.md) for more information.

![Screenshot of the config override panel](game-streaming-dev-home-streaming-config-override.png)

## See also  

[Setting up your Xbox Development Kit for streaming](../../../features/common/game-streaming/game-streaming-setup-xbox-developer-kit.md)


