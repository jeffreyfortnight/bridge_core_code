---
author: aablackm
title: "Managing console settings"
description: "Shows and changes the values of settings for the currently selected console."
ms.assetid: b43e9bb2-eb12-6ecf-42a3-5179a5945653
kindex:
- Managing console settings
- "Xbox Manager, Managing console settings"
ms.author: bunmiogidan
ms.topic: article
edited: '09/24/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox Manager: managing console settings
   
Use this tab to view and change the values of settings for the currently selected console by using the Settings tab of Xbox Manager. Settings are grouped by category, and the categories can be collapsed or expanded to make it easier to find the settings that you want. You can change the settings of the console by editing the settings in this tab.  

> [!NOTE]
> If you've enabled [Xbox Device Portal](../wdp/wdp.md) on your console, the 1706 Dev Preview 1 (or later) build of Xbox Manager recognizes that and replaces the Settings tab with an entirely new version that's provided by [Xbox Device Portal](../wdp/wdp.md) on the console. Also, Xbox Manager adds an Automation tab that hosts the [Xbox Device Portal](../wdp/wdp.md) UI for unattended scripts (and for Xbox One X Development Kits, front panel scripts). If you set a username and password for [Xbox Device Portal](../wdp/wdp.md) on your console, Xbox Manager prompts you for credentials when you connect to the console.  
   
    
## Frequently used settings
To change the Device Name (aka Hostname), go to Device Information/Device Name. A console reboot will be required for the change to take effect.

To change the Sandbox, go to Device Information/Sandbox. A console reboot will be required for the change to take effect.

To change Console Modes, go to Debug/Console Modes. The possible modes are discussed in detail in [Using console modes to test your game](../../../gdk-dev/console-dev/dev-kits/concepts/using-console-modes.md) . A console reboot will be required for the change to take effect.


## Settings available with Xbox Device Portal enabled (Default) 
   
The Settings tab has specific categories when Xbox Device Portal is enabled as shown in the following table.<br/><br/>  
  
<table>

<tr><th>Settings category</th>
<th>Features of each category</th></tr>

<tr><td>Device information</td>
<td>Console information, including OS version, Device ID, and Console ID. The About category provides a Copy button to copy and paste the console information.</td></tr>

<tr><td>Audio</td>
<td>Audio settings, such as Optical audio mode and HDMI audio mode.</td></tr>

<tr><td>Debug</td>
<td>Debugging settings, such as Profiling mode and Debug memory mode.</td></tr>

<tr><td>Display</td>
<td>Display settings, such as Resolution and Color depth.</td></tr>

<tr><td>Game Streaming</td>
<td>Console settings related to game streaming. Note that some actions like enabling a user for remote connect cannot be done from this settings screen.</td></tr>

<tr><td>Localization</td>
<td>Localization settings, such as Geographic region.</td></tr>

<tr><td>Network</td>
<td>Network settings, such as Wireless radio settings.</td></tr>

<tr><td>Power</td>
<td>Power settings, such as Power mode and Timeout.</td></tr>

<tr><td>Preference</td>
<td>Preferences, such as Default home experience.</td></tr>

<tr><td>Storage</td>
<td>Storage settings, such as Default storage device and data-caching settings for Xbox Series X Dev Kits.</td></tr>

<tr><td>System update</td>
<td>System update policy setting.</td></tr>

<tr><td>Unattended script</td>
<td>Unattended settings to restrict or enable unattended script execution.</td></tr>

<tr><td>User</td>
<td>Default user and default user controller pairing.</td></tr>

<tr><td>Visual Studio</td>
<td>Controls Visual Studio pairings.</td></tr>

</table>
  
  
See also [data-caching](deployment.md#RfPC-DataCache).

The Xbox Device Portal Settings tab, with enabled settings, is shown in the following screenshot. 
  
![Screenshot of Xbox Device Portal with the Settings tab enabled](xbom_xdp_settings.png)  
  
  
## Settings available with Xbox Device Portal disabled 
  
The Settings tab has specific categories when Xbox Device Portal is disabled as shown in the following table.
  
  
<table>

<tr><th>Settings category</th>
<th>Features of each category</th></tr>

<tr><td>Common settings</td>
<td>Common settings, such as the access key for the console.</td></tr>

<tr><td>About</td>
<td>Console information, including OS version, Device ID, and Console ID. The About category provides a Copy button to copy and paste the console information.</td></tr>

<tr><td>Audio</td>
<td>Audio settings, such as Optical audio mode and HDMI audio mode.</td></tr>

<tr><td>Debugging</td>
<td>Debugging settings, such as Profiling mode and Debug memory mode.</td></tr>

<tr><td>Display</td>
<td>Display settings, such as Resolution and Color depth.</td></tr>

<tr><td>Network</td>
<td>Network settings, such as Host name and Network type.</td></tr>

<tr><td>Power</td>
<td>Power settings, such as Power mode and Timeout.</td></tr>

<tr><td>System</td>
<td>System settings, such as Time zone, Sandbox ID, and Geographic region.</td></tr>

<tr><td>User</td>
<td>Default user and default user controller pairing.</td></tr>

</table>

   

## Importing and exporting settings  
   
  
When Xbox Device Portal is enabled, the Settings tab includes Import and Export buttons so that you can transfer all settings from one console to another.  
  
<a id="ID4EJD"></a>

   

## See also  

[Configuration (xbconfig.exe)](../commandlinetools/xbconfig.md)  
[Microsoft Game Development Kit console modes](../archive/console-modes-toc.md)


