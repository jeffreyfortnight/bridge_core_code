---
author: M-Stahl
title: "Kernel Memory Usage"
description: "Provides details about how kernel memory is used and how to query the contents."
kindex: Kernel Memory Usage
ms.author: afarrier
ms.topic: article
edited: 01/23/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Kernel memory usage

In Windows and in the Microsoft Game Development Kit (GDK), kernel memory exists as a single pool
that's shared by the kernel and all drivers. Kernel memory is always allocated
out of the system partition.  

The majority of the memory requirements of the kernel are the 
responsibility of the platform and, therefore, they aren't 
charged out of the memory budget of the title. 

However, the following demonstrates when game code is directly responsible for kernel memory
use.  
 * Tracking structures for each virtual memory reservation  
 * Handling of files, events, and thread synchronization objects  
 * Networking  

Titles are expected to provide memory for the kernel usage that they're
directly responsible for. Because kernel memory exists as a single pool,
allocations aren't "splittable" in the same way that platform and title
usage is split for binaries and heaps. 

Instead, a different mechanism is used to enable developers to 
supply the necessary memory in a deterministic way.

The OS allocates nearly all the kernel memory it consumes as part of the
boot sequence for the Microsoft Game Development Kit (GDK) OS. Once booted, typical variations from
platform usage are around 1 to 2 MB.  

When a title process is launched, current kernel memory consumption 
is queried and a "noise floor" is established at 16 MB above the current kernel memory consumption.  

The value is established so that, when the limit is breached, it's a
direct result of title behavior rather than normal OS variation.

Monitoring is implemented by instrumenting the following APIs that are known to
result in kernel memory allocations.
 * `CreateFile`
 * `CreateEvent`
 * `CreateSemaphore`

If a call to one of these APIs occurs while kernel memory usage is
nearing, or has exceeded, the threshold, additional information is
provided through `XError` and the debug stream.  

If kernel memory usage has exceeded the limit, the API 
call fails with a `GetLastError()` value of `ERROR\_NOT\_ENOUGH\_MEMORY`.

The diagnostic output is viewable in an attached debugger,
*xbwatson.exe*, and *xbdbgmon.exe*. 

### Warning (at 14 MB)

The following output appears when a warning triggers at 14 MB.

```
XERROR: HR:8007000E threadID:1096 WARNING: Title is consuming significant kernel pool memory. 
Use XMemGetWorkingSetStatistics to review usage and XMemTransferMemory to raise the quota.
```

### Error (at 16 MB)

The following output appears when an error triggers at 16 MB.

```
\[XMEM\]: Initial Kernel Pool Usage: 19628032  
\[XMEM\]: Current Kernel Pool Usage: 36683776  
\[XMEM\]: Kernel Pool Limit: 36405248
  
Top Consumers:
```

The following table displays the Pool Tag format.  
  
    
| Tag | PagedAllocs | PagedFrees | PagedUsed | NonPagedAllocs | NonPagedFrees | NonPagedUsed |
| --- | --- | --- | --- | --- | --- | --- |
| Even | 0 | 0 | 0 | 238750 | 219461 | 2469856 |
| Thre | 0 | 0 | 0 | 385 | 130 | 620160 |
| Mdl | 0 | 0 | 0 | 3843 | 3079 | 740080 |
| MmRe | 318 | 159 | 693520 | 0 | 0 | 0 |
| MmSt | 563 | 132 | 6133760 | 0 | 0 | 0 |
| File | 185 | 2 | 1096096 | 0 | 0 | 0 |
| TcDM | 0 | 0 | 0 | 1078 | 681 | 1587104 |
| AfdB | 0 | 0 | 0 | 86 | 35 | 1623152 |
| Mmww | 0 | 0 | 0 | 5503 | 705 | 530272 |
| Xvnc | 0 | 0 | 0 | 13 | 6 | 1448784 |
| XFSd | 0 | 0 | 0 | 1473 | 927 | 537040 |
| Sema | 0 | 0 | 0 | 12766 | 150 | 1615552 |
  
The following error also appears. 
  
```
XERROR: HR:8007000E threadID:1164 ERROR: Title has exhausted kernel pool
quota. Common consumers include handles, thread sync. objects, and
virtual address reservations. Use XMemTransferMemory to raise the quota.
```
  
All kernel memory allocations are attributed with a tag (similar to
tagging with `XMEM\_MAKE\_TAG` and `XMemVirtualAlloc`) to indicate the usage
of the memory. The tag can help determine the source of the memory
usage. 

These following table shows the most common "high utilization" tags that are related to title usage.

| Tag | Purpose |
| --- | --- |
| `Even` | Event objects that are allocated with `CreateEvent`. |
| `File` | File handles that are allocated by `CreateFile`. |
| `Sema` | Semaphore objects that are allocated by `CreateSemaphore`. |
| `Mmww` | "Write Watch" bitmaps that are allocated for any `MEM\_RESERVE` for graphics memory in support of Performance Investigator for Xbox (PIX) GPU Captures. |
| `MmSt`, `Mdl` | Control structures that are used by the MM for keeping track of physical page allocations (`XMemAllocatePhysicalPages`, `XMemMapPhysicalPages`), and any file mappings (`CreateFileMapping`, as well as any loaded .dll or .exe files. |
| `XFSk`, `XFsm` | Memory that's used by XRFS, the Win32 file system driver that's used for Loose file deployments and Run-from-PC scenarios. |
| `TcDM`, `AfdB` | Memory that's used by the networking driver. |
  
  
Kernel memory is divided into two broad categories called "Non Paged"
and "Paged." In the Microsoft Game Development Kit (GDK) there isn't a functional difference between
these categories, and they can be treated synonymously.

## Common kernel memory costs

The following tables shows the expected kernel memory costs of each listed action. 

| Action | Cost|
| --- | --- |
| Opening a file | Approximately 2 KB per file handle |
| Events and Semaphores | 128 Bytes per Event or Semaphore (or 12 MB per 100,000) |
| Virtual address reservations | 80 Bytes each (or 7.5 MB per 100,000) |
| `XMemAllocatePhysicalPages` | 128 Bytes per 64-KB physical page |

## Increasing the limit

Smaller titles might have memory usage that fits within the existing limits. 
However larger titles must be provided memory to
support their kernel memory usage. 

The [XMemTransferMemory](../../../reference/system/xmem/functions/xmemtransfermemory.md) API
is used to supply the necessary memory.
  
## Profiling kernel pool usage

Support in PIX for monitoring kernel pool usage isn't available. It's possible to monitor consumption by using xperf and Windows Performance Analyzer (WPA).

Use the following steps to profile kernel memory.

 1. Enter the command `xbrun /x/title xperf -start -on PROC_THREAD+LOADER+POOL -stackwalk PoolAlloc+PoolFree -f d:\krnl.etl`
 1. Perform the title scenario. 
 1. Enter the command `xbrun /x/title xperf -stop -d d:\krnl.merged.etl`
 1. Enter the command `xbcp xd:\krnl.merged.etl %TEMP%\pool_usage.etl`
 1. Open the *pool\_usage.etl* file in WPA and use conduct the analysis as shown in figure 1.
  
**Figure 1. Shows the kernel memory pool analysis in WPA.**
  
![Screenshot of the kernel memory pool analysis in WPA](KernelMemoryWPA.png)
