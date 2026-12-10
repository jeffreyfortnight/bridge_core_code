---
author: M-Stahl
title: "XMemVirtualAlloc"
description: "Reserves, commits, or changes the state of a region of pages in the virtual address space of the calling process."
kindex: XMemVirtualAlloc
ms.author: dannych
ms.topic: reference
edited: 07/02/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemVirtualAlloc  

Reserves, commits, or changes the state of a region of pages in the virtual address space of the calling process.  

> [!NOTE]
> Unlike standard Win32 <a href="/windows/desktop/api/memoryapi/nf-memoryapi-virtualalloc" target="_blank">VirtualAlloc</a>, the memory allocated by this function is *not* guaranteed to be automatically initialized to zero.  

## Syntax  

```cpp
PVOID XMemVirtualAlloc(  
         PVOID BaseAddress,  
         SIZE_T Size,  
         DWORD AllocationType,  
         ULONGLONG XMemFlags,  
         DWORD PageProtection  
)  
```  

### Parameters  


*BaseAddress* &nbsp;&nbsp;\_In\_opt\_  
Type: PVOID  

The starting address of the region to allocate. If the memory is being reserved, the specified address is rounded down to the nearest multiple of the allocation granularity (4K, 64K, or 2MB on Xbox). If the memory is already reserved and is being committed, the address is rounded down to the next page boundary. If this parameter is NULL, the system determines where to allocate the region.  

<br/>
*Size* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  

 The size of the region, in bytes. If the *BaseAddress* parameter is NULL, this value is rounded up to the next page boundary. Otherwise, the allocated pages include all pages containing one or more bytes in the range from *BaseAddress* to *BaseAddress*+*Size*. This means that a 2-byte range straddling a page boundary causes both pages to be included in the allocated region.  

<br/>
*AllocationType* &nbsp;&nbsp;\_In\_  
Type: DWORD  

The type of memory allocation. This parameter must contain one of the following values.  

| Value | Meaning |  
| --- | --- |  
| **MEM_COMMIT**<br/>0x00001000 | Allocates memory charges (from the overall size of memory) for the specified reserved memory pages. To reserve and commit pages in one step, call **XMemVirtualAlloc** with `MEM_COMMIT | MEM_RESERVE`.<br/>Attempting to commit a specific address range by specifying **MEM_COMMIT** without **MEM_RESERVE** and a non-NULL *BaseAddress* fails unless the entire range has already been reserved. The resulting error code is **ERROR_INVALID_ADDRESS**.<br/>An attempt to commit a page that is already committed does not cause the function to fail. This means that you can commit pages without first determining the current commitment state of each page. |  
| **MEM_RESERVE**<br/>0x00002000 | Reserves a range of the process's virtual address space without allocating any actual physical storage in memory. You can commit reserved pages in subsequent calls to the **XMemVirtualAlloc** function, or map physical pages directly using **XMemMapPhysicalPages**.<br/>Other memory allocation functions, such as **malloc** and **new**, cannot use a reserved range of memory until it is released. <br/><br/>Note that the new memory manager in the *Microsoft Game Development Kit (GDK)* on Xbox requires page protection and cache coherency settings at reservation time, this is a change from the previous version of the Xbox OS.|  
| **MEM_RESERVE_PLACEHOLDER**<br/>0x00040000 | A placeholder reserves virtual addresses but does not lock the VA to a page size or page protection. The choice of page size and page protection are selected when replacing the placeholder with a real reservation or commit using **MEM_REPLACE_PLACEHOLDER**. To create a placeholder, call **XMemVirtualAlloc** with **MEM_RESERVE \| MEM_RESERVE_PLACEHOLDER** and PageProtection set to **PAGE_NOACCESS**. Using **MEM_RESERVE_PLACEHOLDER** will always return an address that is 2MB aligned to ensure it can be used with **MEM_2MB_PAGES** in the future.  However, once reserved, the placeholder may be split at any granularity (4K, 64K or 2MB) using VirtualFree with **MEM_RELEASE \| MEM_PRESERVE_PLACEHOLDER**. |  
| **MEM_REPLACE_PLACEHOLDER**<br/>0x00004000 | Replaces a placeholder with a normal private allocation. When you replace a placeholder, BaseAddress and Size must exactly match those of the placeholder. After you replace a placeholder with a private allocation, to free that allocation back to a placeholder, see the **dwFreeType** parameter of **VirtualFree** and **VirtualFreeEx**.|  

This parameter can also specify the following values as indicated.  

| Value | Meaning |  
| --- | --- |  
| **MEM_2MB_PAGES**<br/>0x20000000 | Specifies a page size of 2MB.|  
| **MEM_64K_PAGES**<br/>0x20400000 | Specifies a page size of 64K. |  

> [!NOTE]
> For ERA titles, **MEM_LARGE_PAGES** represented 64K pages, and on Windows desktop represents 2MB pages. Due to ambiguity, it has been removed for the *Microsoft Game Development Kit (GDK)*.

<br/>
*XMemFlags* &nbsp;&nbsp;\_In\_  
Type: ULONGLONG  

Used on Xbox to obtain certain specialized memory types. This parameter must contain one of the following values.  

| Value | Meaning |  
| --- | --- |  
| **XMEM_CPU**<br/>0x00000001 | Allocates memory that is only accessible to the CPU. |  
| **XMEM_GRAPHICS**<br/>0x00000003 | Allocates memory that is accessible by both the CPU and the GPU. Any memory committed with **XMEM_GRAPHICS** will be mapped into the GPU's page tables. |  
| **XMEM_GRAPHICS_32BIT_ADDRESS**<br/>0x00000007 | Specifies that the auto-assigned address is in the low 4GB of the address space. Memory committed using this flag is also accessible by the GPU. |  

On Xbox it's possible to allocate memory with a restricted virtual memory address that guarantees the high bits are not used. Using any of the following values will restrict the address to using on the indicated number of bits. **XMEM_40BIT_ADDRESS** (0x00007000ULL), **XMEM_41BIT_ADDRESS** (0x00006000ULL), **XMEM_42BIT_ADDRESS** (0x00005000ULL), **XMEM_43BIT_ADDRESS** (0x00004000ULL), **XMEM_44BIT_ADDRESS** (0x00003000ULL), **XMEM_45BIT_ADDRESS** (0x00002000ULL), **XMEM_46BIT_ADDRESS** (0x00001000ULL).

> [!NOTE]
> Graphics memory cannot be allocated before the D3D12Device has been created or D3DConfigureVirtualMemory has been called. If memory is requested that will be visible to the GPU, titles are _required_ to also specify explicit graphics page protection flags, there is no longer a default based on CPU page protection settings. This is a change from prior Xbox OS versions.

This parameter can also specify the following values as indicated.  

| Value | Meaning |  
| --- | --- |  
| **XMEM_TOOL**<br/>0x00000010 | Specifies that allocations are charged to the tooling partition instead of the title partition. This flag requires **MEM_2MB_PAGES** or **MEM_64K_PAGES** be specified on the *AllocationType* parameter. |  
| **XMEM_MAPPABLE**<br/>0x00000020 | Specifies that allocation is an address reservation to be used for physical page mappings through [XMemMapPhysicalPages](./xmemmapphysicalpagesscatter.md). This flag requires **MEM_RESERVE** and **MEM_2MB_PAGES** or **MEM_64K_PAGES** to be specified on the *AllocationType* parameter. |  

On Anaconda devices and Dante devices emulating Anaconda, while using the Advanced title memory mode, the following parameters can also be applied.  These parameters are ignored in all other cases.

> [!NOTE]
> These flags are optional.  If not specified, all graphics allocations will default to using XMEM_GPU_OPTIMAL_BANDWIDTH_PREFERRED and all other allocations will default to using XMEM_STANDARD_BANDWIDTH_PREFERRED.

| Value | Meaning |  
| --- | --- |  
| **XMEM_STD_BW_REQ** or <br/>**XMEM_STANDARD_BANDWIDTH_REQUIRED**<br/>0x00000080 | Specifies that allocations must be satisfied using standard bandwidth memory. |  
| **XMEM_STD_BW_PREF** or <br/>**XMEM_STANDARD_BANDWIDTH_PREFERRED**<br/>0x00000180 | Specifies that allocations should prefer standard bandwidth memory only use GPU optimal bandwidth memory if standard bandwidth memory is depleted. |  
| **XMEM_GPU_OPTBW_REQ** or <br/>**XMEM_GPU_OPTIMAL_BANDWIDTH_REQUIRED**<br/>0x00000280 | Specifies that allocations must be satisfied using GPU optimal bandwidth memory. |  
| **XMEM_GPU_OPTBW_PREF** or <br/>**XMEM_GPU_OPTIMAL_BANDWIDTH_PREFERRED**<br/>0x00000380 | Specifies that allocations should prefer GPU optimal  bandwidth memory only use standard bandwidth memory if GPU optimal bandwidth memory is depleted. |  




The *XMemFlags* parameter includes an optional four-character code tag. The characters can be any of a-z, A-Z, 0-9, and $. This function [XMemMakeTag](./xmemmaketag.md) can be used to construct the correct encoding of the tag value in the correct bit position.  The tag can only be associated with committed regions of memory, not reservations. This four-character code tag will be represented by the upper 24 bits of the parameter.  The tag can be retrieved through [XMemVirtualQuery](./xmemvirtualquery.md) and will also be shown in PIX memory analysis. 

Example:

```cpp
PVOID mem = XMemVirtualAlloc(NULL, size, MEM_64K_PAGES | MEM_COMMIT, XMemMakeTag('Fred') | XMEM_CPU, PAGE_READWRITE);
```

<br/>
*PageProtection* &nbsp;&nbsp;\_In\_  
Type: DWORD  

The memory protection for the region of pages to be allocated. If the pages are being committed, you can specify any one of the <a href="/windows/desktop/Memory/memory-protection-constants">Memory Protection Constants</a>.  

The following Xbox-specific values are permitted for *PageProtection* parameter, and one is required when **XMEM_GRAPHICS** or **XMEM_GRAPHICS_32BIT_ADDRESS** is specified. This requirement is a change from the previous version of the Xbox OS. These values can also be specified to other memory management functions (e.g. <a href="/windows/desktop/api/memoryapi/nf-memoryapi-virtualprotect">VirtualProtect</a>) for memory addresses within ranges that were allocated with **XMEM_GRAPHICS**.  

| Value | Meaning |  
| --- | --- |  
| **PAGE_GRAPHICS_NOACCESS**<br/>0x0800 | Specifies that memory will not be accessible on the GPU. |  
| **PAGE_GRAPHICS_READONLY**<br/>0x1000 | Specifies that memory will be read-only on the GPU. |  
| **PAGE_GRAPHICS_READWRITE**<br/>0x2000 | Specifies that memory will be read-write on the GPU. |  
| **PAGE_GRAPHICS_EXECUTE**<br/>0x4000<br/><br/>**GRAPHICS_EXECUTE_READ**<br/>0x8000<br/><br/>**PAGE_GRAPHICS_EXECUTE_READWRITE**<br/>0x10000 | Specifies that memory will be executable on the GPU. This is required for command buffers. |  

This parameter can also specify the following value as indicated.

| Value | Meaning |  
| --- | --- |  
| **PAGE_GRAPHICS_COHERENT**<br/>0x20000 | Specifies that memory shared with the GPU will be kept coherent between CPU and GPU caches. |  
| **PAGE_GRAPHICS_NOCACHE**<br/>0x40000 | Specifies that memory is not cached on access by the GPU. This flag is only applicable on Xbox Series X&#124;S consoles. |  


### Return value
Type: PVOID

If the function succeeds, the return value is the base address of the allocated region of pages.  

If the function fails, the return value is **NULL**. To get extended error information, call <a href="https://msdn.microsoft.com/library/windows/desktop/ms679360(v=vs.85).aspx">GetLastError</a>.  



## Remarks  

Each page has an associated <a href="/windows/desktop/Memory/page-state">Page State</a>. The **XMemVirtualAlloc** function can perform the following operations:  
* Commit a region of reserved pages
* Reserve a region of free pages
* Simultaneously reserve and commit a region of free pages

**XMemVirtualAlloc** cannot reserve a reserved page. It can commit a page that is already committed. This means you can commit a range of pages, regardless of whether they have already been committed, and the function will not fail.  

You can use **XMemVirtualAlloc** to reserve a block of pages and then make additional calls to **XMemVirtualAlloc** to commit individual pages from the reserved block. This enables a process to reserve a range of its virtual address space without consuming physical storage until it is needed.  

If the *BaseAddress* parameter is not **NULL**, the function uses the *BaseAddress* and *Size* parameters to compute the region of pages to be allocated. The current state of the entire range of pages must be compatible with the type of allocation specified by the *AllocationType* parameter. Otherwise, the function fails and none of the pages are allocated. This compatibility requirement does not preclude committing an already committed page, as mentioned previously.  

The **XMemVirtualAlloc** function can be used to reserve a region of memory within the virtual address space of the calling process that is designated for mapping physical pages. This region of memory can then be used to map physical pages into and out of virtual memory as required by the application. The **MEM_RESERVE** and **MEM_64K_PAGES** values must be set in the *AllocationType* parameter; the **MEM_COMMIT** value must not be set. **XMEM_MAPPABLE** must be set on the *XMemFlags* parameter. Address space reserved this way is committed by using the [XMemMapPhysicalPages](./xmemmapphysicalpagesscatter.md) API.  

The <a href="/windows/desktop/api/memoryapi/nf-memoryapi-virtualfree">VirtualFree</a> function can decommit a committed page, releasing the page's storage, or it can simultaneously decommit and release a committed page. It can also release a reserved page, making it a free page.  

In addition to providing extension for Xbox-specific memory traits, this API diverges from <a href="/windows/desktop/api/memoryapi/nf-memoryapi-virtualalloc">VirtualAlloc</a> by not enforcing a contract that the memory returned is guaranteed to be zero-initialized. Nor will **XMemVirtualAlloc** guarantee to preserve the prior memory contents. Most use cases for **XMemVirtualAlloc** in games involve obtaining graphics memory (which typically does not benefit from being zero initialized) or adding memory to heap implementations which obtain little useful value from zero initialization. Furthermore, it is trivial for a caller to implement zero-initializing the return memory at a time of their choosing. By not enforcing this guarantee of <a href="/windows/desktop/api/memoryapi/nf-memoryapi-virtualalloc">VirtualAlloc</a>, the implementation of **XMemVirtualAlloc** has more flexibility to be able to provide higher performance.  

**XMemVirtualAlloc** also diverges from <a href="/windows/desktop/api/memoryapi/nf-memoryapi-virtualalloc">VirtualAlloc</a> in that memory that is obtained through this API call is immediately available. By contrast, memory addresses returned by <a href="/windows/desktop/api/memoryapi/nf-memoryapi-virtualalloc">VirtualAlloc</a> will be populated with physical pages only on first-access through an expensive page-fault operation.  

Memory allocated with **XMemVirtualAlloc** is expected to be freed with <a href="/windows/desktop/api/memoryapi/nf-memoryapi-virtualfree">VirtualFree</a>.  

The **PAGE_NOCACHE** and **PAGE_WRITECOMBINE** page protection flags are fixed at memory reserve time and cannot be changed during a later commit request. Any attempt to change the status of one of these flags when memory is committed will be silently ignored. The memory commit will succeed but the memory will have the original state for these flags. 

Examples:

```cpp
// Allocate standard CPU only memory, using default (4K) pages
PVOID cpuMemory = XMemVirtualAlloc (NULL,
                                    1024 * 1024,
                                    MEM_RESERVE | MEM_COMMIT,
                                    XMEM_CPU,
                                    PAGE_READWRITE);
```
```cpp
// Allocate 1MB of tooling memory using 64K pages
PVOID cpu64kmemory = XMemVirtualAlloc (NULL,
                                       1024 * 1024,
                                       MEM_64K_PAGES | MEM_RESERVE | MEM_COMMIT,
                                       XMEM_TOOL | XMEM_CPU,
                                       PAGE_READWRITE);
```
```cpp
// Allocate 2MB graphics memory
PVOID gfx64kmemory = XMemVirtualAlloc (NULL,
                                       2 * 1024 * 1024,
                                       MEM_2MB_PAGES | MEM_RESERVE | MEM_COMMIT,
                                       XMEM_GRAPHICS,
                                       PAGE_READWRITE | PAGE_GRAPHICS_READONLY);
```
```cpp
// Allocate 1MB of graphics memory using 64K pages in 32b address space
PVOID gfxmemory32b = XMemVirtualAlloc (NULL,
                                       1024 * 1024,
                                       MEM_64K_PAGES | MEM_RESERVE | MEM_COMMIT,
                                       XMEM_GRAPHICS_32BIT_ADDRESS,
                                       PAGE_READONLY | PAGE_GRAPHICS_READWRITE);
```
```cpp
// Reserve 1GB of CPU visible VA space using 64K pages
PVOID cpuReserve = XMemVirtualAlloc (NULL,
                                     1024 * 1024 * 1024,
                                     MEM_64K_PAGES | MEM_RESERVE,
                                     XMEM_CPU,
                                     PAGE_READWRITE);

// Now commit the first 2MB of the reservation
PVOID cpuCommit = XMemVirtualAlloc (cpuReserve,
                                    2 * 1024 * 1024,
                                    MEM_COMMIT,
                                    XMEM_CPU,
                                    PAGE_READWRITE);
```
```cpp
// Reserve 4MB of visible VA space intended for direct physical page mapping
// Note that physical pages are always 64KB and this reservation assumes
// any allocations will be in 32 or 64 page (2MB\4MB) blocks
PVOID physicalReserve = XMemVirtualAlloc (NULL,
                                          4 * 1024 * 1024,
                                          MEM_2MB_PAGES | MEM_RESERVE,
                                          XMEM_GRAPHICS | XMEM_MAPPABLE,
                                          PAGE_READONLY | PAGE_GRAPHICS_COHERENT | PAGE_GRAPHICS_READWRITE);
```


## Requirements  

**Header:** xmem.h  

**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## See also  

[XMem reference](../reference\system\xmem/xmem_members.md)  
[XMemMapPhysicalPages](./xmemmapphysicalpagesscatter.md)  
<a href="/windows/desktop/api/memoryapi/nf-memoryapi-virtualfree">VirtualFree</a>  


