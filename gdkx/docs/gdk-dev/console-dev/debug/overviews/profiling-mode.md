---
author: M-Stahl
title: "Profiling Mode"
description: "Describes enabling, disabling, and the purpose of Profiling Mode."
ms.assetid: a9f1f548-58ca-34e8-3857-faacb097f9f7
kindex:
- Profiling Mode (PIX)
- PIX Profiling Mode
- PIX, Profiling Mode
ms.author: mtoepke
ms.topic: article
edited: 12/16/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Profiling Mode


Profiling Mode for Game OS titles changes the default memory allocation of a console at boot-time to move additional memory to profiling tools such as [PIX](../tools\tools-console\pix/pix.md) by removing memory from the System OS. This enables profiling tools to place runtime allocations outside the title memory space. Otherwise, titles would need to reserve scarce memory to enable profiling features.  


Profiling Mode is focused entirely on Game OS titles. It's intended to be used when the title is running in full-screen mode with no shared apps in snap mode. If you're co-developing shared apps with your exclusive app, we recommend that you profile your Game OS titles separately, then disable Profiling Mode before running your shared apps.  


Because Profiling Mode is a boot-time change, changes to Profiling Mode are persistent and the console must be rebooted for any change to take effect. Profiling Mode can be set from within PIX or with the [Configuration (xbconfig.exe)](../tools\tools-console\commandlinetools/xbconfig.md) tool from the command line.  


#### To enable Profiling Mode  

   1. In the GDK command prompt, run the following command:   
      ```
      xbconfig ProfilingMode=on  
      ```

   1. In the command prompt, reboot the console by using **xbreboot**. After the console has rebooted, Profiling Mode will be enabled.  



#### To disable Profiling Mode  

   1. In the GDK command prompt, run the following command:   
      ```
      xbconfig ProfilingMode=off  
      ```

   1. In the command prompt, reboot the console by using **xbreboot**. After the console has rebooted, Profiling Mode will be disabled.  



 [PIX](../tools\tools-console\pix/pix.md) will prompt you to enable Profiling Mode whenever disabled PIX functionality is triggered. For example, when requesting a Timing Capture against a console with Profiling Mode disabled, PIX will prompt you to enable Profiling Mode and then reboot the console. PIX requires that Profiling Mode be enabled on a console for full functionality. When Profiling Mode isn't enabled, only the System Monitor and GPU Capture features are supported, with the limitation that GPU Captures require free memory in the title's memory space to succeed. All other features of PIX requiring a remote console are disabled, including Timing Captures and GPU Capture analysis.  

<a id="ID4EAC"></a>



## See also  

[Xbox console game development (environment and tools)](../_content/TOC.md)  


