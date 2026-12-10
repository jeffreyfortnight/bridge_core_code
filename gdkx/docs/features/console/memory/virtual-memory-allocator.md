---
author: M-Stahl
title: "Virtual Memory Allocator"
description: "Describes the details on the Microsoft Game Development Kit (GDK) virtual memory allocator."
kindex: Virtual Memory Allocator Details
ms.author: afarrier
ms.topic: article
edited: 10/06/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Virtual Memory Allocator

## Contents

[How it works](#how-works)

[Expensive Operations](#expensive)

[Other cases](#other-cases)

[Misc](#misc)

<span id="how-works"></span>

## How it works

The memory manager contains three main free lists, a list of 2MB, 64K,
and 4K free pages. For titles running on an Xbox Series X&#124;S with Advanced
memory enabled where both GPU Optimal Bandwidth and Standard Bandwidth
are available, these three lists become six. You can see the size of the
free lists in a PIX timing capture taken with the Memory option enabled.

This is the high-level algorithm the memory manager goes through when
memory is committed. The process is similar between `XMEM_CPU` and
`XMEM_GRAPHICS` memory allocations with one additional step
required with `XMEM_GRAPHICS` which is mentioned below.

Figure 1: Flowchart for virtual memory allocation

![Image of flowchart for virtual memory allocation](virtual-memory-allocator.png)

If not enough contiguous physical pages are found to create a requested
64K or 2MB page the memory manager needs to coalesce pages to defragment
memory to create contiguous regions.

Figure 2: Flowchart for coalescing memory

![Image of flowchart for coalescing memory](virtual-memory-coalesce.png)

<span id="expensive"></span>

## Expensive Operations

There are several operations in the allocation steps that are the most
likely cause for an expensive request to reserve or commit memory.

### Converting physical pages between `PAGE_READWRITE` and `PAGE_WRITECOMBINE`

If the system can't find a free page that already has the correct cache
attributes it will use another page and change that page's cache
attributes to match the correct attributes. However, when changing the
cache attributes of a page then any possible cache entries for that page
need to be flushed and/or invalidated.

The TLB needs to be flushed to force the CPU to reload the updated page
table entry with the new cache attributes.

The L1, L2, and L3 caches work on physical addresses so it's possible that some
contents from a previous usage of that page exist. These entries need to
be invalidated to avoid a possible issue where that cached data is used
in a later operation which would cause corruption. This invalidation
needs to happen for the L1, L2, and L3 caches on all the CPU cores.

### Coalescing pages

If memory has become fragmented it may not be possible to directly satisfy a request for 64K or 2MB pages.
When this happens the memory manager needs to defragment memory to coalesce contiguous 4K pages. 

> [!NOTE]  
> A 2MB request needs contiguous 64K pages which is instead treated as a request for contiguous 4K pages. Only 4K pages are available as valid pages that can be moved to reduce fragmentation.

There are several ways a title can affect if a physical page is
available to be moved for defragmentation. Pages allocated through
[XMemAllocatePhysicalPages](../../../reference/system/xmem/functions/xmemallocatephysicalpages.md) are never available for defragmentation.
Pages currently being used by the hardware (for example the destination
of a file I/O operation) cannot be moved as well. There are various
other ways physical pages can be temporarily unavailable, however those
are outside the direct control of the developer.

There are two main operations that happen during defragmentation that
are the major contributors to its overhead. The first is looking for
available pages that can be moved that would lead to being able to
create a larger block of contiguous memory. The second is moving the
physical page, this involves copying the memory from the old physical
page to the new physical page, updating the page table to point to the
new physical page, and invalidating any related cache entries.

### Graphics allocation

Allocations using `XMEM_GRAPHICS` have an additional tax that can be
expensive in some cases. The issue is that the Xbox One only has 40b of
addressing for the GPU, which is why there's a global 1TB limit on all consoles.
Also, to conserve memory for GPU page tables, the virtual address space is
restricted even further. The default is 20MB for GPU page tables which
maps to 159GB of virtual address space. A title can tune this themselves
using the [D3DConfigureVirtualMemory](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/functions/d3dconfigurevirtualmemory) API.

<span id="other-cases"></span>

## Other cases

There are various other cases that can occur that are related to a
title's behavior that can impact performance in relation to the memory
manager.

### Page Trimming heuristic

The memory manager has a heuristic that detects when the ratio between
available physical pages and allocation requests crosses a threshold.
This is done to detect if it needs to preemptively start freeing
physical pages because more memory allocations will happen soon. When
the threshold is crossed, it will aggressively start to trim the working
sets.

The trim operation happens on a background thread where the memory
manager scans all memory in use and ages out pages from the working set.
If the contents of the physical page can be reconstructed later it's
available to be trimmed, for example read-only memory mapped files or
file cache pages.

The most common place where this process can happen is when a title
"land-grabs" all available memory, usually at title startup. The
amount of available physical pages went down incredibly quickly which
causes the heuristic threshold to be crossed. However, once the process
is done a title shouldn't see it happen anymore because the rate of
allocations seen by the memory manager will significantly drop as most
requests are satisfied by the title from its "land-grab".

> [!NOTE]
> Page trimming can also occur during a memory allocation if the
system determines that it can trim pages to satisfy an allocation request.

### 4K allocations

4K allocations have the most potential to cause fragmentation. If there
are no available pages in the 4K free list a free 64K page is split into
16 contiguous 4K pages that can be used to satisfy the 4K page request.
If later a title does not release one of the 4K pages from this region
it can't be coalesced back into the single 64K page without the defragmentation process running.

A major difference between 4K pages vs. 64K and 2MB pages is when those
physical pages are actually committed. A request to commit memory using 4K pages
will only increase the memory usage count for a title. The memory
manager won't actually commit the physical pages during the [XMemVirtualAlloc](../../../reference/system/xmem/functions/xmemvirtualalloc.md)
call, but rather the first time the page is touched by the title.
Because the memory usage count has already been increased it's
guaranteed there will be an available 4K physical page.

However, 64K and 2MB page allocations are required to use contiguous physical 4K
pages, even if there is enough memory available it may not be possible
to create enough contiguous 4K pages to satisfy the request. Because of
this the physical pages are fully committed in the call to
[XMemVirtualAlloc](../../../reference/system/xmem/functions/xmemvirtualalloc.md). This avoids the possibility of a random crash later in the title when it first accesses the page and the
memory manager can't find a contiguous block.

### Cache manager

Files that are opened without the `FILE_FLAG_NO_BUFFERING` flag
automatically use the cache manager for all their read/write operations.
The cache manager will allocate memory to buffer the requests even if
the request is already aligned on a 4K boundary. However, the buffer is
kept around in memory to potentially satisfy future requests. The cache
manager can also perform read-ahead operations which will use more
memory. The read-ahead helps to potentially satisfy future requests
more quickly.

The cache manager keeps a single 256MB block of reserved memory for each
file opened without the `FILE_FLAG_NO_BUFFERING` option. As needed 4K
aligned sub-blocks are committed within the 256MB reservation. This
reserved block is treated as a "fixed" window within the file, adjacent
locations in the file map to adjacent memory blocks. If
a read happens outside the current 256MB window the entire 256MB block
is released and a new 256MB block is reserved aligned to the new read
location.

The 256MB reservation creates additional page table entries within the
kernel. This causes an increased cost on kernel memory for the increased number
of page table entries in use for all the files opened without the `FILE_FLAG_NO_BUFFERING`
flag vs. no extra page table entries for files opened with the flag. However, memory committed within
the 256MB reservation is considered the lowest priority and is usually
selected first for eviction during both the coalesce operation as well
as the page trimming operations.

<span id="misc"></span>

## Misc

### Xbox Series X&#124;S Advanced memory

There are two available bandwidths of memory when a title is running on
an Xbox Series X&#124;S with the Advanced memory configuration, GPU Optimal and
Standard. The split between these bandwidth options happens at the
physical page level. Because of this there are two separate sets of free
page lists (4K, 64K, 2MB). As mentioned above the size of these free
page lists can be seen in PIX.

If the title chooses either `XMEM_GPU_OPTIMAL_BANDWIDTH_PREFERRED`
or `XMEM_STANDARD_BANDWIDTH_PREFERRED` when calling
[XMemVirtualAlloc](../../../reference/system/xmem/functions/xmemvirtualalloc.md) the memory manager 
is allowed to use any combination of
available memory bandwidth choices. The memory manager will attempt to
first satisfy as much of the request as possible in the preferred
bandwidth. If it can't satisfy the entire request, it will then attempt
to satisfy the remaining amount from the other bandwidth.

When the memory manager needs to allocate from the other available
bandwidth, it must go through the entire physical page allocation
process again. The first attempting to satisfy as many physical page requests as
possible in the preferred bandwidth, then attempt to satisfy the
remaining physical page requests in the other bandwidth.

> [!NOTE]
> There are no contiguous physical pages spanning GPU Optimal and
Standard bandwidth memory. The coalesce process stays entirely within
the current bandwidth.

