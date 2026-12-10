---
author: aablackm
title: "Automatic recovery update settings"
description: "Describes the automatic update settings for the console OS recovery version."
ms.assetid: f5d9de18-3875-79e9-6ce3-6ccf3e76f8a3
kindex:
- Automatic recovery update settings
- recovery, automatic update settings
- automatic recovery update settings
- Xbox services, Automatic recovery update settings
- Xbox services, Recovery
- Xbox services, Automatic update settings
- Xbox services, Recover update settings
- Xbox services, Console OS recovery
ms.topic: article
edited: '08/28/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Automatic recovery update settings
   
  
This topic contains information about automatic updates, including how to change the default settings and how automatic updates affect your workflow. All newly activated Xbox One Development Kits automatically update their console OS when a new version is released. This is similar to how retail consoles are updated.  
  
> [!NOTE]
> Automatic updates are enabled by default for dev kits that were first activated on or after April 24, 2017. No changes were made to dev kits that were activated before that date.  
  
  
The following update options are available.   
   
   *  **I install OS recovery updates manually**: Automatic OS recovery updates are disabled.  
   *  **Auto-install latest production OS recovery**: The console is updated when a new version of the OS recovery has been released to the general population of retail consoles.  
   *  **Auto-install latest developer preview OS recovery**: The console is updated to an early preview of the next version of the OS recovery. 

 
<a id="ID4EAC"></a>

   

## Change your dev kit update settings  
   
  
To determine which update setting your dev kit is currently using, start [Developer Home (Dev Home) on the console](../../../tools/tools-console/devhome/devhome.md), select [Settings](../../../tools/tools-console/devhome/devhome-settings.md) on the menu, and then go to the **OS recovery update settings** pane.  
   
  
Change the update setting in one of the following ways.   
   
   *  From the **OS recovery update settings** pane in the [Settings page in Dev Home](../../../tools/tools-console/devhome/devhome-settings.md).   
   *  From the **System Update** section in the [Settings tab in Xbox Manager](../../../tools/tools-console/xbom/manager-tool-console-settings.md).   
   *  From a browser by using [Xbox Device Portal (Windows Device Portal on Xbox)](../tools\tools-console\wdp/wdp.md). Connect to your dev kit, select **Settings** on the menu, and then go to the **System Update Settings** section.   
   *  From an [unattended setup script](./unattended-setup-script.md) (March 2017 recovery or later).   

  
<a id="ID4END"></a>

   

## Automatic updates and your workflow  
   
  
A newly released recovery build is listed as *available*. Consoles apply available updates only when they're idle (no apps or Xbox One ERAs in the foreground, and no activity).  
   
  
Within about a week, a new build will become *mandatory*. Consoles that are set to instant-on mode will most likely take mandatory updates in the middle of the night without your involvement. However, you might be affected if your console is active for most of the day.   
   
  
If your dev kit isn't running a mandatory build, it will eventually be forced to update when it's connected to and requests information from Xbox services.   
  
<a id="ID4E3D"></a>

   

## See also  

[Dev Home overview](../tools\tools-console\devhome/devhome-settings.md)

[Device Portal overview](../tools\tools-console\wdp/wdp.md)

[Configuring your dev kit with an unattended setup script](./unattended-setup-script.md)



