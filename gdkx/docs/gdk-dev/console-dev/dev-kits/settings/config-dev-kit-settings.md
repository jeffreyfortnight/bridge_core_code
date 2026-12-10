---
author: M-Stahl
title: "Configuring development kit settings"
description: "Configuring development kit settings"
kindex: Configuring development kit settings
ms.author: cpick
ms.topic: article
edited: 10/08/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Configuring Development Kit settings
 
After connecting your development computer to your development kit, you'll probably want to change several settings before using the development kit. These settings are described in this topic. For the complete list, see [Xbox Manager](../tools\tools-console\xbom/xbom.md), [Configuration (xbconfig.exe)](../tools\tools-console\commandlinetools/xbconfig.md), or the Developer Settings page in the Settings app.

With the exception of Dim Timeout, all the following settings are configured on the console.

<a id="ID4ETB"></a>


## Profiling Mode  
   
Profiling Mode sets additional system-reserved memory to [PIX](../tools\tools-console\pix/pix.md) and other profiling tools when a title is running on the Game OS.  There are several alternatives for setting Profiling Mode.
   
   * From PIX.  

   * From Xbox Manager.
 
   * From the GDK command prompt, run `xbconfig ProfilingMode=on`.

   * From the command prompt, restart the console by using [Reboot (xbreboot.exe)](../tools\tools-console\commandlinetools/xbreboot.md). After the console has restarted, Profiling Mode will be enabled.

   * On the **Developer Settings** page on the console, select **Enable profiling for game OS titles**.
  
<a id="ID4EDD"></a>

   
  
<a id="ID4EOD"></a>

   

## Sandbox ID
   
By providing content isolation for an individual development kit, a sandbox offers a clean environment for development and testing. To run samples, you'll need to set the sandbox ID, which is either XDKS.1 (the default) or your own development sandbox ID. 

You can set the sandbox ID on the Developer Settings page on the console, or by using Xbox Manager or xbconfig.
   
  

  
<a id="ID4EAE"></a>

   

## System Idle Timeout  
   
System Idle Timeout is the number of minutes that will elapse before the console powers down if the user doesn't provide any input. 

To configure System Idle Timeout 

1. Launch **Settings**.  
1. Select **Power & startup**.
1. Select **turn off after**. 
1. From the drop-down list, select your setting.  

  
<a id="ID4EDF"></a>

## Dim Timeout  

Dim Timeout is the number of minutes that will elapse before the console screen dims to half its brightness if the user doesn't provide any input. Because Dim Timeout can't be changed on the console, you'll have to change it in Xbox Manager or xbconfig.

