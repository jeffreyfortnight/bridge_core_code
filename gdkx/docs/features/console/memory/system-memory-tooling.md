---
author: M-Stahl
title: "Configuring Memory for your title and dev kit"
description: "Describes configuring memory for your title and Development Kit."
kindex:
- Configuring Memory
- performance
- Profiling Mode
- ProfilingMode
- Title Memory
- Extra Title Memory
- XboxOneXTitleMemory
- XboxAnacondaTitleMemory
- XMEM_TOOL
ms.author: dannych
ms.topic: article
edited: 10/22/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Configuring memory for your title and dev kit

This topic describes how a title configures its retail memory performance and how to enable extra title memory for development purposes.


## Configuring title memory on Xbox One X & Xbox Series X Dev Kit
Titles running on Xbox One X and Xbox Series X have access to up to 8.9 GB and 13 GB of memory, respectively. Because the needs of modern games can vary widely, this value is configurable by the title developer. Some games might want a consistent memory profile across the Xbox family of consoles, and others may need more memory to load higher resolution textures or perform Xbox One X/Xbox Series X-specific optimizations. You can choose between two states for your title memory configuration on Xbox One X and Xbox Series X.

<a id="ID4EWC"></a>

| Console Type | Console Mode | Title Memory Mode | Title Memory |  Tools Memory |
| :---| :---:  | :---:  | :---: | ---: | 
| Xbox One/Xbox One&nbsp;S ||| 5,120 MiB | 1,012 MiB |
| Xbox One&nbsp;X || Standard<br/>Advanced | 8,128 MiB<br/>9,152 MiB | 2,024 MiB<br/> 1,012 MiB |
| &nbsp; | &nbsp; | &nbsp; | &nbsp; | &nbsp;  |
| Xbox One&nbsp;X Devkit | Xbox One / Xbox One S || 5,120 MiB | 5,028 MiB |
| Xbox One&nbsp;X Devkit | Xbox One X test | Standard<br/>Advanced | 8,128 MiB<br/>9,152 MiB | 2,024 MiB<br/> 1,012 MiB |
| Xbox One&nbsp;X Devkit | Xbox One X Devkit [44] | Standard<br/>Advanced | 8,128 MiB<br/>9,152 MiB | 14,168 MiB<br/>13,156 MiB |
| &nbsp; | &nbsp; | &nbsp; | &nbsp; | &nbsp;  |
| Xbox Series S || Standard<br/>Advanced | 7,998 MiB<br/>8,572 MiB | N/A |
| Xbox Series X || Standard<br/>Advanced | 10,208 MiB<br/>13,312 MiB | N/A |
| &nbsp; | &nbsp; | &nbsp; | &nbsp; | &nbsp;  |
| Xbox Series&nbsp;X Devkit | Lockhart Profiling (Xbox Series S) | Standard<br/>Advanced | 7,998 MiB<br/>8,572 MiB | 6,056 MiB<br/>6,048 MiB |
| Xbox Series&nbsp;X Devkit | Anaconda Profiling (Xbox Series X) | Standard<br/>Advanced | 10,208 MiB<br/>13,312 MiB | 9,614 MiB<br/>15,666 MiB |
| Xbox Series&nbsp;X Devkit | Scarlett 40GB | | 37,156 MiB ||



See [Microsoft Game Development Kit console modes](../archive/console-modes-toc.md) for more information about configuring console mode.<br/>


### Configuring title memory in MicrosoftGame.config
   
In [MicrosoftGame.config](../../../reference/system/microsoftgameconfig/microsoftgameconfig-schema.md), there are three elements that manage title memory mode. The XboxOneXTitleMemory element manages the title memory mode for your Xbox One title running on an Xbox One X. The XboxLockhartTitleMemory and XboxAnacondaTitleMemory element manages the title memory mode for your Xbox Series X&#124;S title running in "LockhartProfiling" or "AnacondaProfiling" modes on a Xbox Series X Dev Kit.  The allowed values for these elements are "Standard" and "Advanced". 

For Xbox One X, Standard provides 7.9 GB while Advanced provides the title with 8.9 GB. The 1 GB difference is not given back to the system when Standard is chosen, it is applied to [Xbox Game Cache](../../../gdk-dev/console-dev/overviews/file-system/xbox-game-cache.md) to boost I/O performance for the title. 

For Xbox Series S, Standard provides 7.7 GB of memory.  The majority of this (7904 MiB) is "GPU Optimal Bandwidth" memory with a peak access speed of 224 GB/s, and the remaining (94 MiB) is standard (56 GB/s).  Advanced provies an additional 574 MiB, with 128 MiB being "GPU Optimal Bandwidth".  When the Standard memory mode is chosen, the difference is handed back to the system in order to eliminate the need to suspend and quick resume the title under certain circumstances (like launching a URL in the system's web browser in the foreground).

For Xbox Series X, Standard provides 10 GB of memory operating at the peak available bandwidth of 560 GB/sec to the GPU (GPU Optimal Bandwidth).  Advanced provides the title with access to an additional 3 GB that is capable of a peak bandwidth of 336 GB/sec to the GPU (Standard Bandwidth).  As with the Xbox One X, if the Standard memory mode is chosen, the difference is not given back to the system.  It is applied to system features such as [Xbox Game Cache](../../../gdk-dev/console-dev/overviews/file-system/xbox-game-cache.md) to enhance support of the title when it is active.


## Configuring and accessing extra memory during development
When ProfilingMode is enabled, extra memory is made available to your title that can be used during development for anything from game engine tools to unoptimized game assets.   
  
This extra memory is shared between the title and tooling such as [PIX](../../../tools/tools-console/pix/pix.md). The total amount of memory that is available when ProfilingMode is enabled depends on the dev kit hardware and, for an Xbox One X dev kit and Xbox Series X Dev Kit, the console mode.
  
The extra memory is made visible to the title in two ways:  
   
* The ExtraTitleMemory config setting can be used to specify how much extra memory is made available directly to your title via all of the standard memory allocation routines.  
* Any memory not assigned via the ExtraTitleMemory setting can be accessed by specifying the XMEM_TOOL flag when calling [XMemVirtualAlloc](../../../reference/system/xmem/functions/xmemvirtualalloc.md) or [XMemCreateWin32Heap](../../../reference/system/xmem/functions/xmemcreatewin32heap.md). For more information about how to use the XMEM_TOOL heap in your tools, please see the Allocating memory on XMEM_TOOL heap section as follows. 

   
  
ExtraTitleMemory config settings can be set by using [DevHome](../../../tools/tools-console/devhome/devhome.md), [Xbox Manager](../../../tools/tools-console/xbom/xbom.md), [Xbox Device Portal (Windows Device Portal on Xbox)](../tools\tools-console\wdp/wdp.md), or the [xbConfig](../../../tools/tools-console/commandlinetools/xbconfig.md) command-line tool.  
 
<a id="ID4EPC"></a>

   

### Additional information about using extra memory during development
   
* Using extra memory in your title reduces the amount of memory available to tools like [PIX](../../../tools/tools-console/pix/pix.md). We recommend leaving at least 512MB of memory for [PIX](../../../tools/tools-console/pix/pix.md).  
* Tools will generally run using the platform memory reservations.  In some cases a tool will require the use of title memory.  These allocations will be made using the XMEM_TOOL flag until the XMEM_TOOL pool is exhausted and then they will attempt to allocate from the default memory pool.  The ToolingMemoryOverflow flag can be set to false to prevent this spillover. Note that there are still some cases where [PIX](../../../tools/tools-console/pix/pix.md) and other tooling may take title memory even if you've specified that it shouldn't by using the ToolingMemoryOverflow setting. These cases will be fixed in a future release of the GDK.
* Changing Console Modes doesn't change the Profiling Mode setting. Extra Memory will still be available to your title and to PIX and tools. To turn off extra memory, turn off Profiling Mode. See [Using Console Modes to test your game](../../../gdk-dev/console-dev/dev-kits/concepts/using-console-modes.md) for more information on Console Modes.  
  
<a id="ID4EWD"></a>

   

### Turning on Profiling Mode  
   
  
To access extra title memory, turn on Profiling Mode in the Performance tab in [DevHome](../../../tools/tools-console/devhome/devhome.md), the settings tab in [Xbox Manager](../../../tools/tools-console/xbom/xbom.md), the Settings page in [Xbox Device Portal (Windows Device Portal on Xbox)](../tools\tools-console\wdp/wdp.md), or the xbConfig command-line tool.  
   
  
In [DevHome](../../../tools/tools-console/devhome/devhome.md), turn on Profiling Mode by using the **PIX** settings in the Performance tab. If you want tools to spill into title memory (if needed), select **Allow PIX and other tools to overflow and use your game's memory**.  
   
  
![Configuring Extended Memory Settings](xbom_extended_memory_settings.png)  
  
<a id="ID4EVE"></a>

   

### Configuring extra title memory  
   
  
After Profiling Mode is turned on, you can configure how much extra memory is made directly available to your title and how much is made available on the XMEM_TOOL heap. By default, no extra memory is made available to your title. You can change this default setting in the Performance tab in [DevHome](../../../tools/tools-console/devhome/devhome.md), the settings tab in [Xbox Manager](../../../tools/tools-console/xbom/xbom.md), the settings page in [Xbox Device Portal (Windows Device Portal on Xbox)](../tools\tools-console\wdp/wdp.md), or the [xbConfig](../../../tools/tools-console/commandlinetools/xbconfig.md) command-line tool.  
   
  
In Dev Home, selecting the **Manage tool memory** button in the **PIX** settings in the Performance tab brings up a slider control that lets you configure how much extra memory to give to your title:  
   
  
![Managing Tools Memory](xbom_manage_tools_memory.png)  
   
  
[Xbox Manager](../../../tools/tools-console/xbom/xbom.md) and [Xbox Device Portal (Windows Device Portal on Xbox)](../tools\tools-console\wdp/wdp.md) expose the ability to configure extra memory by using the **Additional Memory for Title** and **Title Memory Overflow** settings. Specifying a value for **Additional Memory for Title** expands title memory (and shrink tooling memory) by the number of Megabytes you indicate.  
   
  
![Configuring Additional Title Memory](xbom_additional_memory_for_title.png)  
   
  
To configure extra memory by using the [xbConfig](../../../tools/tools-console/commandlinetools/xbconfig.md) command-line tool, use the **ExtraTitleMemory** and **ToolingMemoryOverflow** settings.  
  
<a id="ID4EQG"></a>

   

## Allocating tooling  
   

Accessing tooling memory requires the use of flags passed through to the appropriate allocations.

### XMemVirtualAlloc

[XMemVirtualAlloc](../../../reference/system/xmem/functions/xmemvirtualalloc.md) should use the XMEM_TOOL flag.
```c++
    // Allocate 1 MB of tooling memory by using 64 K pages. 
    PVOID cpu64kmemory = XMemVirtualAlloc (NULL, 
                                           1024 * 1024, 
                                           MEM_64K_PAGES | MEM_RESERVE | MEM_COMMIT, 
                                           XMEM_TOOL | XMEM_CPU, 
                                           PAGE_READWRITE); 
```

### XMemIsToolsMemAvailable / XMemCreateWin32Heap

[XMemIsToolsMemAvailable](../../../reference/system/xmem/functions/xmemistoolsmemavailable.md) / [XMemCreateWin32Heap](../../../reference/system/xmem/functions/xmemcreatewin32heap.md) should use the XMEM_HEAP_TOOL flag.
```c++
    //  
    // XMemIsToolsMemAvailable and XMemCreateWin32Heap example. 
    //  
 
    DWORD HeapType = XMemIsToolsMemAvailable() ? XMEM_HEAP_TOOL : XMEM_HEAP_DEFAULT; 
 
    // Create a dev scratch usage heap on tools or title that isn't limited in size. 
    HANDLE ScratchHeap = XMemCreateWin32Heap(HeapType, 0);   
```


> [!NOTE]
> Allocations for tooling memory will fail if the requested amount of tooling memory is not available. It will not spill over to title memory. 
Although the pages returned from allocations made with the XMEM_TOOL flag are guaranteed to not take away title memory, the page table entries for all memory including tooling memory are always paid for from the title space.
  
<a id="ID4EEH"></a>
   

### Querying memory on the XMEM_TOOL heap  
   
  
The [XMemGetWorkingSetStatistics](../../../reference/system/xmem/functions/xmemgetworkingsetstatistics.md) API can be used to get current statistics about memory on the XMEM_TOOL pool, including its configured size and the amount of memory that's currently available.  For an example, refer to [XMemGetWorkingSetStatistics](../../../reference/system/xmem/functions/xmemgetworkingsetstatistics.md).


## See also  

 [Performance page for Developer Home on the console (Dev Home)](../../../tools/tools-console/devhome/devhome-performance.md)

 [Microsoft Game Development Kit console modes](../archive/console-modes-toc.md)

 [XMemVirtualAlloc](../../../reference/system/xmem/functions/xmemvirtualalloc.md)

 [XMemGetWorkingSetStatistics](../../../reference/system/xmem/functions/xmemgetworkingsetstatistics.md)



