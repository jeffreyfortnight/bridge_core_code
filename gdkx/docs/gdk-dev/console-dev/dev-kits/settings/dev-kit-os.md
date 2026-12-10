---
author: M-Stahl
title: "Flashing the OS recovery onto your Development Kit"
description: "Describes flashing the OS recovery onto your dev kit."
kindex:
- Flashing the OS recovery onto your development kit
- Xbox services, Flashing the OS recovery onto your Development Kit
ms.author: cpick
ms.topic: article
edited: 07/23/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Flashing the OS recovery onto your Development Kit

Dev kits come with a preinstalled version of the Xbox One OS. Be sure to update this OS to the latest released version. You can enroll your dev kit in a flight group to receive automatic updates. You can also continue to apply new updates manually as they are released on Partner Center.

The recovery version on your dev kit must be greater than or equal to the version of the Microsoft Game Development Kit (GDK) tools that you're using. They must be greater than or equal to the Game eXtensions Development Kit (GXDK) version (headers, libs, and *GameOS.xvd*) that you're using.



<a id="ID4E5"></a>


## Enroll your dev kit console for automatic updates  

This option is available for consoles that are running the August 2016 or later recovery.  

   1. On your development console, open **Dev Home**.  
   1. Navigate to the **Settings** tab.
   1. Under **OS recovery update settings**, choose one of the following three options.
      * **I install OS recovery updates manually** (default)  
      * **Auto-install latest production OS recovery**
      * **Auto-install latest developer preview OS recovery**

If you choose an auto-install option, the console takes OS updates from Xbox services as is done by a retail console. The preview recovery closely aligns with the consumer preview program. However, updates might not be published on the same schedule.  

<a id="ID4EMC"></a>


## Manually apply updates to your dev kit console  

1. On your development PC, go to [Xbox Developer Downloads](https://aka.ms/gdkdl).
1. Download the Xbox Recovery Update that contains the latest version of the OS image.  
1. Extract the downloaded .zip file into a folder.  
1. Use either Xbox Manager or the command prompt to flash the OS recovery onto your dev kit.
   * Use the steps in [Xbox Manager](../tools\tools-console\xbom/xbom.md) to flash the OS recovery onto your dev kit.  
   * Alternatively, perform the following steps at the command prompt.  
     1. Open the Microsoft Game Development Kit (GDK) command prompt. Run [Connect (xbconnect.exe)](../tools\tools-console\commandlinetools/xbconnect.md) to ensure that the correct IP address of the dev kit is selected as the default value.
     2. On your development PC, navigate to the folder where you extracted the OS image. Run *XboxOneUpdate.bat* or *XboxOneUpdateNoReset.bat*. This takes 5 to 10 minutes.
        * *XboxOneUpdate.bat* removes any installed apps as part of the recovery process.
        * *XboxOneUpdateWithoutReset.bat* preserves the installed apps. <br/>  
        
     

In addition to installing a recovery by using the XboxOneUpdate script, you can now install the latest recovery by using a USB drive. For more details, see [Offline system update](https://support.xbox.com/help/hardware-network/console/system-update-solution).   



