---
author: aablackm
title: "Using console modes to test your game"
description: "Describes how to use console modes to test your game."
kindex:
- console modes
- profiling
Kindex: performance -  emulation -  console type -  test
ms.author: dmcmahon
ms.topic: article
edited: 04/22/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Using console modes to test your game
   
> [!IMPORTANT]
> Changing console mode requires a restart. This limitation will be removed in a future release of the Microsoft Game Development Kit (GDK).  
   
  
The Xbox One&nbsp;X Development Kits and Xbox Series X Dev Kits are designed so that you can test the behavior of your title across a range of console performance and programming characteristics. Using this functionality, you can validate that your title is robust for variations in console performance, running well across the family of Xbox devices.  
   
  
For more information about writing titles that are robust across a range of console performance and programming characteristics, see [Writing Change Resilient Games (Xbox One > All NDA Whitepapers)](https://aka.ms/xgddl).  
   
  
The Xbox One&nbsp;X dev kit and Xbox Series X Dev Kit do this by providing a set of console modes. You can set console modes in the following ways.
   
   *  In Developer Home on the Console (Dev Home) [Performance page](../tools\tools-console\devhome/devhome-performance.md)  
   *  In Xbox Manager [Managing console settings](../tools\tools-console\xbom/manager-tool-console-settings.md)  
   *  In Xbox Device Portal (Windows Device Portal on Xbox) [Settings page](../tools\tools-console\wdp/windows-device-portal-on-xbox-settings.md)  
   *  By using [Configuration (xbconfig.exe)](../tools\tools-console\commandlinetools/xbconfig.md) (see Debugging section, ConsoleMode)

   
> [!IMPORTANT]
> Console modes represent an approximation of the other Xbox platforms by using an Xbox One&nbsp;X or Xbox Series X Dev Kit. Use them to ensure that your title is robust to differences in performance and to spot-check the behavior of your title on other members of the Xbox family of devices during day-to-day development. When doing the final validation of your title's performance, we recommend that you validate the Xbox One family titles across an Xbox One&nbsp;S dev kit and Xbox One&nbsp;X dev kit. For Xbox Series X&#124;S titles, we recommend that you validate on a Xbox Series X&#124;S dev kit in both "LockhartProfiling" and "AnacondaProfiling" modes.
 
<a id="ID4ERC"></a>

   

## Console modes  
   
  
The following tables summarize performance characteristics for console modes on Xbox One X&nbsp;dev kits and Xbox Series X Dev Kits. Carefully read the additional information that follows the tables.  
   

### Xbox One&nbsp;S dev kit console modes

| Console mode| Mode accuracy| CPU frequency (GHz)| GPU frequency (MHz)| GPU CUs | ESRAM| Title memory (MB)| Dev kit memory available|
| --- | --- | --- | --- | --- | --- | --- | --- |
| Xbox One&nbsp;S Mode (default)| Most accurate GPU and memory performance. Accurate memory profile.| 1.75| 914| 12| Yes| 5,120 | No |
| Xbox One Mode| Most accurate GPU and memory performance. Accurate memory profile.| 1.75| 853| 12| Yes| 5,120 | No |

### Xbox One&nbsp;X dev kit console modes

| Console mode| Mode accuracy| CPU frequency (GHz)| GPU frequency (MHz)| GPU CUs| ESRAM| Title memory (MB)| Dev kit memory available|
| --- | --- | --- | --- | --- | --- | --- | --- |
| Xbox One&nbsp;X Dev Kit Mode with 40 CUs (default) | GPU CU count matches retail. The overall performance has a small positive delta. | 2.3| 1,172| 40| No| 8,128&ndash;9,152 | Yes |
| Xbox One&nbsp;X Dev Kit Mode with 44 CUs| Boosted GPU performance compared to retail. | 2.3| 1,172| 44| No| 8,128&ndash;9,152 | Yes |
| Xbox One&nbsp;X Retail Mode| Most accurate GPU and memory performance. Accurate memory profile. | 2.3| 1,172| 40| No| 8,128&ndash;9,152 | No |
| Xbox One&nbsp;S Test Mode| Approximate| 1.75| 914| 12| Emulated| 5,120 | Yes |
| Xbox One Test Mode| Approximate| 1.75| 853| 12| Emulated| 5,120 | Yes |

### Xbox Series X Dev Kit console modes

| Console mode| Mode accuracy| CPU frequency (GHz)| GPU frequency (MHz)| GPU CUs| Title memory (MB)| Title Memory Bandwidth (GB/s) | Dev kit memory available|
| --- | --- | --- | --- | --- | --- | --- | --- |
| Anaconda Profiling Mode (default)| Most accurate GPU and memory performance. Accurate memory profile. | 3.6| 1,825| 52| 10,208&ndash;13,312 | 560 GB/s + 336 GB/s  | Yes |
| Lockhart Profiling Mode| Most accurate GPU and memory performance for Xbox Series S. | 3.6| 1,565| 20| 7,998&ndash;8,572 |  224 GB/s + 56 GB/s | Yes |
| Scarlett 40GB Mode | More memory is available at a higher bandwidth. | 3.6| 1,825| 52| 37,156 |  560 GB/s | No |
|Lockhart 40GB Mode | More memory is available while maintaining CPU and GPU performance characteristics of Series S with with non-representative memory performance. | 3.6| 1,565| 20 | 37,156 |  560 GB/s | No |


<a id="ID4E1D"></a>

   

### Additional information  
   
* Titles running on Xbox One&nbsp;X and Xbox Series X have access to up to 9,152 MB and 13,312 MB of memory, respectively. The default on Xbox One&nbsp;X and Xbox Series X is 8,128 MB and 10,208 MB of memory, respectively. For more information about configuring the amount of memory for your title, see [Configuring memory for your title and dev kit](../features\console\memory/system-memory-tooling.md) 
* Changing console modes doesn't change the Profiling Mode setting. Extra memory will still be available to your title, to [PIX](../tools\tools-console\pix/pix.md), and to tools. To turn off extra memory, turn off Profiling Mode. For more information about Profiling Mode and title memory, see [Configuring memory for your title and dev kit](../features\console\memory/system-memory-tooling.md).  
* You can determine which console mode your game is running by using the [XSystemGetDeviceType](../reference\system\xsystem\functions/xsystemgetdevicetype.md) API.  When using the Lockhart 40GB mode, you will need to use [XSystemGetDeviceType](../reference\system\xsystem\functions/xsystemgetdevicetype.md) to check for XboxScartlettLockhart and  [XMemGetWorkingSetStatistics](../reference\system\xmem\functions/xmemgetworkingsetstatistics.md) to inspect the GameLimit member for additional memory.
* Console modes attempt to emulate the behaviors of the selected console as much as possible. For example, when you're using Xbox One Test Mode, you can't use 4K or HDR because these features aren't available on this hardware.
* PIX GPU Captures taken on a dev kit configured with a console mode can be later analyzed on a console of the actual type.  For example, captures takes on an Xbox One X dev kit using the Xbox One S Console Mode can then be analyzed on an Xbox One S console for accurate PIX GPU performance measurements. 
   

## See also  

 [Performance page for Developer Home on the console (Dev Home)](../tools\tools-console\devhome/devhome-performance.md)  
 [Microsoft Game Development Kit console modes](../archive/console-modes-toc.md)  
 [Configuring memory for your title and dev kit](../features\console\memory/system-memory-tooling.md)  



