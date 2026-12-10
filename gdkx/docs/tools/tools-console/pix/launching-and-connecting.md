---
author: aablackm
title: "Launching PIX and connecting to consoles"
description: "Describes where to find PIX after setup and how to connect to consoles."
ms.assetid: 51c96aba-250e-295f-4488-eb5c72b44539
kindex:
- Launching PIX and Connecting to Consoles
- PIX, Launching PIX and Connecting to Consoles
ms.author: stevenpr
ms.topic: article
edited: 10/07/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Launching PIX, connecting to consoles, and taking captures

The Gaming eXtensions Development Kit (GXDK) setup program installs PIX to the C:\Program Files (x86)\Microsoft GDK\bin folder on your development PC. Start menu entries are also created to launch PIX. The Start menu entry for the Gaming eXtensions Development Kit (GXDK) version of PIX is *PIX GXDK*.

> [!NOTE]
> If you have one or more versions of [PIX for Windows](../../tools-pc/pix-for-windows.md) installed, or a version of PIX from the July 2018 (or earlier) Xbox One Software Development Kit, in addition to the Gaming eXtensions Development Kit (GXDK) version of PIX, you'll also see Start menu entries for those versions. Make sure you choose the entry titled PIX Gaming eXtensions Development Kit (GXDK) to launch the Gaming eXtensions Development Kit (GXDK) version of PIX. For information about how to take PIX captures when you have the Xbox One Software Development Kit and the Gaming eXtensions Development Kit (GXDK) installed side-by-side, see [Compatibility with Xbox One Software Development Kit titles](#ID4EFAAD).
>   

If you've configured a default console, PIX connects to that console the first time it starts. To configure a default console, use [xbconfig](../commandlinetools/xbconfig.md), [Xbox Manager](../xbom/xbom.md), or [Windows Device Portal](../wdp/wdp.md).

PIX supports connecting to multiple consoles simultaneously. To add additional consoles, select the **Home** tab in the upper-left corner of PIX, and then select **Connect**.

![Add a console in the Connect UI](pix-connecting.png)   

To add an additional console, select the **Add** button and enter either the host name or the IP address of the console you'd like to add. The Connect UI also provides options to tell PIX to connect to individual consoles at startup. You can also specify the set of consoles to use when running analysis of GPU captures.

PIX creates one device connection layout for each console you've connected. The default layout contains two primary views. 

* The [System Monitor](./pix.md) view displays the value of a configurable set of performance counters.  
* The Xbox Connection view includes a set of buttons for taking the various captures that PIX provides. For more information, see [Analyzing title performance](./analyzing-system-performance.md).

![Xbox Connection and System Monitor views](pix-connected.png)   

<a id="ID4EFAAD"></a>

## Compatibility with Xbox One Software Development Kit titles

The version of PIX that ships in the Gaming eXtensions Development Kit (GXDK) can't be used to take captures of titles built with the July 2018 (or earlier) Xbox One Software Development Kit. The converse is also true&mdash;the version of PIX that ships in the Xbox One Software Development Kit can't be used to take captures of Gaming eXtensions Development Kit (GXDK) titles.

Two copies of PIX are present if both the Xbox One Software Development Kit and the Gaming eXtensions Development Kit (GXDK) are installed on the same development PC. The Gaming eXtensions Development Kit (GXDK) version is in C:\Program Files (x86)\Microsoft GDK\bin. The XDK version is in C:\Program Files (x86)\Microsoft Durango XDK\bin. The Start menu contains one icon for each version of PIX.

![Start menu showing two copies of PIX installed](pix_xdk_gxdk_icons.png)

PIX prevents you from taking a capture of the wrong type of title. You see the following error: "This Title was built using an Xbox One Software Development Kit which is not supported by the GSDK version of PIX. Please use PIX from July 2018 XDK to connect to this Title, or update to the latest GSDK." 

![PIX error message](pix_gxdk_xdk_error.png)

The same restriction applies when opening captures. An error is displayed if you try to open a capture in the Gaming eXtensions Development Kit (GXDK) PIX that was taken with the Xbox One Software Development Kit PIX and vice versa.

## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)



