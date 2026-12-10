---
author: M-Stahl
title: "Microsoft Game Development Kit (GDK) memory manager technical details"
description: "Describes the technical details of the Microsoft Game Development Kit (GDK) memory manager."
kindex: "Microsoft Game Development Kit (GDK) memory manager technical details"
ms.author: mikester
ms.topic: article
edited: '08/18/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Microsoft Game Development Kit memory manager technical details  

## Memory partitions

Memory partitions are fundamental components of the memory manager. They're a mechanism for dividing memory into separately managed regions that are completely isolated from each other. A process is created with a specific partition association and, by default, all memory charges that are associated with that process are satisfied by the owning partition. Within Windows, there's typically just one memory partition (the system partition) present. During the start of the Microsoft Game Development Kit (GDK) game OS, the two additional memory partitions are created and configured. Furthermore, all memory partitions have their page files disabled and manage only physical RAM.

The primary method for obtaining memory from a memory partition is through a call to `VirtualAlloc`, `XMemVirtualAlloc`, `XMemAllocatePhysicalPages`, and related APIs in the family.  

For security reasons, memory is typically zero-initialized prior to being returned from the OS. Zeroing memory is an expensive operation. To mitigate the cost, the memory manager doesn't assign physical pages of RAM to an allocation until the first access for any given memory page, incurring an expensive page fault operation. While this has the effect of making the call to `VirtualAlloc` very fast (it just records a commit charge and obtains a base address), it amortizes the cost of assigning physical pages to an allocation across the actual usage of the memory itself.

This behavior is undesirable for games. Therefore, the Microsoft Game Development Kit (GDK) memory manager has been customized to provide better behavior for games. In the title and tools partition, allocations made by `XMemVirtualAlloc` for 64 KB and 2 MB page sizes are returned uninitialized (this was also the case in the Xbox One ERA OS). Additionally, these allocations have all their physical pages gathered and assigned at allocation time instead of on first use, which makes the true cost measurable as part of the allocation.

> [!NOTE]
> Allocations made by `VirtualAlloc` still follow the typical behavior, including zero-initializing of pages. This is to help ensure compatibility with existing code by using `VirtualAlloc` because often, the zero-initialized memory is relied on.

## Win32 heap support for memory partitions and large pages

Although most AAA games will manage most of their memory within their own custom allocator implementations, the Win32 heap is used extensively by the system code and occasionally by game code. This is the heap implementation that underpins the `HeapAlloc` APIs that are used by the C runtime (CRT) implementations of, for example, `malloc` and `new`. Additionally, platform APIs make use of the Win32 heap for temporary storage that's too large to be allocated on the stack.

The Microsoft Game Development Kit (GDK) uses the "segment heap" that was introduced in Windows 10, which is a vastly superior component to the version of the NT heap that's available in the Xbox One ERA OS. The game process heap is configured to use 2 MB page sizes that helps to reduce TLB misses, improving memory performance and reducing how often the heap allocates additional pages from the memory manager.  

Internally, Win32 heaps use a hybrid of several strategies that are employed, depending on the size of the allocation (as shown in the following diagram). 

For small allocations (\< 16 KB), the Win32 heap uses a fine-grained block allocator strategy called the low-fragmentation heap (LFH). It uses 128 different block sizes spread out in an exponentially growing progression from 16 bytes up to 16 KB. Allocations from these buckets are performed by using lock-free synchronization algorithms.  

Between 16 KB and 512 KB, the Win32 heap uses a standard heap design with a coalescing free list that combines adjacent free memory to reduce fragmentation. When operating on these variable size allocations, the heap uses a critical section to manage concurrent access.  

Both the LFH and the variable size heap modes share a back-end page allocator and portions of the free memory lists to reduce the memory footprint taken by the heap after large allocation/free cycles have occurred. 

Above 512 KB, the Win32 heap relies more heavily on passing allocations through to `VirtualAlloc` and keeping only a limited free list.

![A diagram that shows Win32 heap memory](mem_tech_heap.png)


## Load-time import redirection

The Microsoft Game Development Kit (GDK) OS contains a customized loader that classifies every module that's loaded as being either a system module or a title module. Modules from the C:\ drive of the Game OS are considered system modules as well as a select set of DLLs that are typically delivered alongside the game (for example, *vcruntime140.dll*). The loader then uses this classification to direct imported functions that are related to memory management to implementations that target specific memory partitions (system or title). This is the primary way that isolation of memory usage between game and platform components is achieved.  

Import address table manipulation is a well-known technique for directing the target for API calls. By implementing this redirection within the loader before any code runs, the OS avoids security issues and race conditions that are typically associated with this type of modification (as shown in the following diagram). 

![A diagram that shows memory load-time import redirection](mem_tech_load_redirect.png)

### Page tables

The Xbox One CPU adheres to the AMD64 standard 4-level *page table* model that's common to all modern CPUs found in PCs today. To facilitate translation from virtual addresses to physical addresses, some additional memory must be used as a page table (a sparsely populated look-up table that maps between the virtual addresses and physical addresses).

The memory that's required for supporting the page table is allocated from the title partition of the process as needed. In effect, this memory is like a small additional tax that's levied on most `VirtualAlloc`, `XMemVirtualAlloc`, `XMemMapPhysicalMemory`, and similar API calls. The page table memory is returned as the corresponding allocations are freed.  

As part of `VirtualFree`, the Microsoft Game Development Kit (GDK) memory manager recursively inspects all levels of the page table and aggressively releases all memory in the page table that's no longer needed for address translations. However, memory that's decommitted (instead of released) still retains its page table allocation until its virtual address range is also released.

Using 64 KB as a page size is very common with Xbox One game code development. This is a size that's supported natively within the Xbox One GPU. However, it's not a standard page size for AMD64 CPUs. Instead, a 64 KB page consists of 16 consecutive entries for 4 KB pages in the CPU page tables.  

For more details about computing the amount of memory that's needed by the page table, see [Diagnostics and memory tracking](./system-memory-diagnostics.md).

