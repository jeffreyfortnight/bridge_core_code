---
author: M-Stahl
title: "Introduction to memory"
description: "Provides an overview of how memory works in the Microsoft Game Development Kit (GDK)."
kindex: Memory
ms.author: mikester
ms.topic: article
edited: '08/18/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Memory

## Introduction

Unlike most computing applications, where multiple applications must be allowed to run simultaneously on their hardware, games consoles try to guarantee the game exclusive access to the resources of the device. While most consoles have lower specifications than high-end gaming PCs, this allows console games to be optimized explicitly for their target platform and thereby deliver ultra-high&ndash;quality experiences that surpass those you might expect from looking at raw hardware statistics. 

Today, gamers expect features (especially social and online functionality) that come at a cost and require some relaxation of the resource guarantee to support that functionality. This allows service and platform providers like Xbox to implement those features in a consistent way across games.

The Microsoft Game Development Kit (GDK) provides game developers with high-performance, deterministic, and predictable access to physical memory. While our previous Xbox One ERA OS memory manager met many of the needs of game developers, much feedback was provided about how to improve it. For example, historically, memory resource sharing between game code and platform services wasn't as deterministic as it could have been.

We've rebuilt the memory manager to address these issues while taking care to retain the aspects we were most successful at. 

Our new architecture provides more concrete and deterministic guarantees that game developers want and expect. The architecture maintains the performance optimizations and flexibility that Xbox One games have come to rely on.

## Architecture diagram

The following diagram shows the memory architecture of the Microsoft Game Development Kit (GDK).

![Diagram of the Microsoft Game Development Kit memory architecture](mem_overview_arch.png)

## Key features


 - Substantial similarity to the Xbox One ERA system to build on existing developer knowledge and expertise:

   - Including optimizations for allocating 64 KB/2 MB pages as uninitialized memory

   - `XMemAlloc` API family

   - Physical page allocation and mapping at 64 KB granularity

 - Hard isolation of memory consumption between game components and non-game (platform) components

 - Runtime tracking of all memory consumption in the title partition space

 - All Win32 heaps using 2 MB pages for performance  

 > [!NOTE] 
 > Source code for the default implementation of `XMemAlloc` and `XMemFree` is installed as part of the Microsoft Game Development Kit (GDK). See *\GXDK\gameKit\Source\amd64\heap.c*.  

## Overview

### Memory partitions

The Microsoft Game Development Kit (GDK) memory architecture continues the "three pool" model that was created for the Xbox One ERA OS. Within this architecture, each pool has explicit ownership over specific categories of memory usage.

 - **System partition:** Responsible for system processes and platform allocations as well as platform executable pages

 - **Title partition:** Responsible for all memory consumption that's driven by the game process and the game's executable pages

 - **Tools partition:** An optional memory pool that can be used to isolate extended/debug memory from retail memory (only available in Development Kits)

Memory partitions are implemented internally as unique instances of the OS memory manager where each partition has ownership over dedicated quotas of physical memory. Different partitions can also have their own behavioral policies&mdash;for example, paging and zero-initialization behavior. The title partition is configured to provide the best performance for game processes, and its behavior is tuned to provide the following:
 - Normally during allocation, the Windows memory manager will zero-fill memory pages as a security measure. For the title partition, this functionality is disabled, returning that performance to your title.


For details about kernel memory usage, see [Kernel memory usage](./kernel_memory_usage.md).

### Separation of title and system memory allocations

The Microsoft Game Development Kit (GDK) game OS ensures isolation of system and game memory utilization via the memory partitions. All processes are assigned a memory partition at launch time. Because all system processes are launched within the system memory partition, those processes can't allocate any memory from the title partition that's used by the game. The title process, on the other hand, uses the title partition and obtains its memory from this dedicated pool. 

Several customizations are applied to the title process on launch to achieve isolation of memory allocations between the title and system code. These include the following:

 - A file system mini-filter driver monitors each file mapping and classifies the file as a system file (such as *kernelbase.dll*) or a game file. System files are tagged to be allocated against the system partition, while game files are charged to the title partition.

 - Separate Win32 heaps are created in both the system and the title partitions (the title heap is created on first use), which own heap allocations made by system and title code, respectively.

 - Allocation-related APIs called through the import address table of each module are redirected at load-time to separate implementations that service the allocation either from the system or the title partition, depending on the source DLL.

As a result of this, the system partition becomes responsible for the cost of loading OS and platform binaries and any persistent or transient memory allocations that are incurred.

### Memory costs that are charged to the title

The title partition remains responsible for covering the following:

 - Memory footprint of the code and data/content specific to the game process.
 
 - All modified data sections (that is, copy-on-write sections) of modules that are loaded by the game process.

 - Thread stack space.
 
 - Page table entries needed for virtual to physical address translation by the game process.

 - The memory needed to create buffers that are passed into System API calls.

 - The memory needed to capture the results of System API calls, async operations, and notifications.

 - Other metadata that's necessary to use features. For example, the heap requires metadata to track allocations. They're charged to the title partition for any allocations that it performs.

### Monitoring memory utilization and allocation calls

The Microsoft Game Development Kit (GDK) memory system has extensive support for monitoring and tracking memory use at runtime.  

The `XMEM_SET_ALLOCATION_HOOKS` macro enables tracking of memory that's returned through calls to `XMemAlloc`. Additionally, all Win32 heap allocations can be monitored through a configured tracking callback (see [XMemSetWin32HeapTrackingHooks](../../../reference/system/xmem/functions/xmemsetwin32heaptrackinghooks.md)) to catch any usage of `malloc`/`new`/`HeapAlloc`.  

Finally, the `XMemGetWorkingSetStatistics` and [XMemVirtualQuery](../../../reference/system/xmem/functions/xmemvirtualquery.md) APIs can be used to provide detailed snapshots of physical and virtual memory utilization. [XMemVirtualQuery](../../../reference/system/xmem/functions/xmemvirtualquery.md) is very similar to `VirtualQuery`, but it returns additional information that isn't available from `VirtualQuery`, including page size and ownership (system or game) of the memory.  

For more information about the APIs that are available for runtime memory tracking, see the Tracking memory section of [Porting your title to use the Microsoft GDK Game OS memory manager](./system-memory-porting.md).


## Partition sizes

 A significant change for this release compared to previous releases is that the console is configured to provide the same memory configuration that your title is expected to experience in the *retail consumer* environment. 
 
 Additionally, support for the tools partition has been added. The [Porting your title to use the Microsoft GDK Game OS memory manager](./system-memory-porting.md) topic describes changes that have been made to provide a deterministic memory accounting model. Developers are now guaranteed a consistent pool of memory for their code, while ensuring that platform binaries and transient allocations are charged to a system pool of memory that's separate from the title addressable memory space.

### Profiling mode

Profiling mode is an option that diverts some of the System OS resources to the game and is necessary for tools such as PIX to work at full capacity. Some features, such as Hub Apps, Game DVR, and Microsoft Edge, might have a degraded experience or might not work at all when profiling mode is enabled. It can be enabled or disabled with Xbox Manager, *xbconfig.exe* (on Windows PC), *wdconfig.exe* (on console), or the Developer Home Shell on the console to restore the functionality of these features.

When profiling mode is enabled, there's additional extended/debug memory that can optionally be added to the title pool if more memory is necessary. To add more memory to the title space, use the following:

```
  xbconfig ExtraTitleMemory=<value>
```

Alternatively, turn on the toggle in the **Extra Title Memory** setting in Xbox Manager or the Developer Home Shell.

#### Memory configuration

The memory configuration is described in the following table. 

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

> [!NOTE]
> Tools memory in the previous table is only available if profiling mode is enabled.


