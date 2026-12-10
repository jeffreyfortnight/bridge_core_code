---
author: aablackm
title: "Performance page (Dev Home)"
description: "Simulates various hard drive activity and CPU usage conditions for troubleshooting purposes."
ms.assetid: d40056bc-76bc-c123-4d36-973ec46d11fc
kindex:
- Performance page (Dev Home)
- Dev Home, Performance page
- Performance page, Dev Home
ms.author: bunmiogidan
ms.topic: article
edited: 06/15/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Performance page (Dev Home)
   
  
The Performance page of Developer Home (Dev Home), shown in the following screenshot, simulates various hard drive activity and CPU usage conditions for troubleshooting purposes.  

![A screenshot of Dev Home that shows the Performance page](performance-page-dev-home-1.png)  
  
The Performance page contains the following panes.  

   * [Disk simulation](#ID4EEB)  
   * [CPU simulation](#ID4EOB)  
   * [Console mode](#ID4EYB)  
   * [Extended memory settings](#ID4EIC)  

<a id="ID4EEB"></a>

## Disk simulation  

Use the Disk simulation pane to simulate hard drive activity from the system or other apps.  
  
<a id="ID4EOB"></a>

## CPU simulation  
  
Use the CPU simulation pane to simulate activity on CPU6 (the shared core).  
  
<a id="ID4EYB"></a>

## Console mode  

Use the Console mode pane to test the behavior of your title across a range of console performance characteristics (CPU, GPU, and memory). Use this mode to validate your title by using console modes to test across a range of target devices.

Xbox One&nbsp;X Development Kit console modes are as follows.

 * **Xbox One&nbsp;X Dev Kit Mode with 40 CUs (Default):** Used for rapid iteration of builds in which performance is secondary (with matching GPU CU count with the retail Xbox One&nbsp;X device)
 * **Xbox One&nbsp;X Dev Kit Mode with 44 CUs:** Used for rapid iteration of builds in which performance is secondary (boosted GPU performance compared to the retail Xbox One&nbsp;X device)
 * **Xbox One&nbsp;X Retail Mode:** The most accurate GPU and memory performance/profile compared to the retail Xbox One&nbsp;X device's performance
 * **Xbox One&nbsp;S Test Mode:** An approximate representation of the retail Xbox One&nbsp;S device's performance
 * **Xbox One Test Mode:** An approximate representation of the retail Xbox One device's performance

<br/>

Xbox Series X Dev Kit console modes are as follows.

 * **Scarlett 40GB Mode:** Used for rapid iteration of builds in which performance emulation of retail devices is not necessary. 
 * **Anaconda Profiling Mode:** Used for profiling performance of Xbox Series X. Disabling optional title memory and debug memory also allow this mode to emulate retail Xbox Series X performance.
 * **Lockhart Profiling Mode:** Used for profiling the performance of Xbox Series S.

<br/>

For more information, see [Using console modes to test your game](../../../gdk-dev/console-dev/dev-kits/concepts/using-console-modes.md).
  
<a id="ID4EIC"></a>

## Extended memory settings  
  
Use the Extended memory settings pane to enable *Profiling Mode*. It changes the default memory allocation of a console at startup to move additional memory to profiling tools, such as PIX, by removing memory from the System OS. This enables profiling tools to place runtime allocations outside the title memory space. Otherwise, titles would need to reserve scarce memory to enable profiling features. For more information, see [Configuring memory for your title and dev kit](../../../features/console/memory/system-memory-tooling.md).
  
<a id="ID4EVC"></a>

## See also  

[Developer Home (Dev Home)](./devhome-settings.md)  
[Microsoft Game Development Kit console modes](../archive/console-modes-toc.md)

