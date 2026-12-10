---
author: M-Stahl
title: "XMemAllocatePhysicalPages"
description: "Allocates contiguous physical pages for the specified subject process."
kindex: XMemAllocatePhysicalPages
ms.author: dannych
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemAllocatePhysicalPages  

Allocates contiguous physical pages for the specified subject process.  

## Syntax  

```cpp
BOOL XMemAllocatePhysicalPages(  
         ULONGLONG XMemFlags,  
         PULONG_PTR NumberOfPages,  
         PULONG_PTR PageArray  
)  
```  

### Parameters  

*XMemFlags* &nbsp;&nbsp;\_In\_  
Type: ULONGLONG  

Specifies the requirements of the allocated pages.

| Type | Details |  
| --- | --- |  
| **XMEM_2MB_CLUSTERS**<br/>0x20000000| Requires allocated pages to be returned in groups of 32 contiguous pages (2MB).  Each cluster of 32 pages will start on a 2MB physical alignment.  NumberOfPages must be a multiple of 32 when this flag is used. |  

On Anaconda devices and Dante devices emulating Anaconda, while using the Advanced title memory mode, the following parameters can also be applied.  These parameters are ignored in all other cases.

| Value | Meaning |  
| --- | --- |  
| **XMEM_STD_BW_REQ** or <br/>**XMEM_STANDARD_BANDWIDTH_REQUIRED**<br/>0x00000080 | Specifies that allocations must be satisfied using standard bandwidth memory. |  
| **XMEM_STD_BW_PREF** or <br/>**XMEM_STANDARD_BANDWIDTH_PREFERRED**<br/>0x00000180 | Specifies that allocations should prefer standard bandwidth memory and only use GPU optimal bandwidth memory if standard bandwidth memory is depleted. |  
| **XMEM_GPU_OPTBW_REQ** or <br/>**XMEM_GPU_OPTIMAL_BANDWIDTH_REQUIRED**<br/>0x00000280 | Specifies that allocations must be satisfied using GPU optimal bandwidth memory. |  
| **XMEM_GPU_OPTBW_PREF** or <br/>**XMEM_GPU_OPTIMAL_BANDWIDTH_PREFERRED**<br/>0x00000380 | Specifies that allocations should prefer GPU optimal bandwidth memory and only use standard bandwidth memory if GPU optimal bandwidth memory is depleted. |  

*NumberOfPages* &nbsp;&nbsp;\_Inout\_  
Type: PULONG_PTR  

Pointer to a variable containing the number of 64KB pages to allocate. Upon completion, returns the number of 64 KB pages *actually* allocated.  

*PageArray* &nbsp;&nbsp;\_Out\_writes\_to\_(*NumberOfPages,*NumberOfPages)  
Type: PULONG_PTR  

Pointer to user memory to store the allocated 64KB page numbers.
Pointer to an array to store the page frame numbers of the allocated memory.  

The size of the array that is allocated should be at least the *NumberOfPages* times the size of the **ULONG_PTR** data type.  

Do not attempt to modify this buffer. It contains operating system data, and corruption could be catastrophic. The information in the buffer is not useful to an application.


### Return value
Type: BOOL

If the function succeeds, the return value is **TRUE**.  

Fewer pages than requested can be allocated. The caller must check the value of the *NumberOfPages* parameter on return to see how many pages are allocated. All allocated page frame numbers are sequentially placed in the memory pointed to by the *PageArray* parameter.  

If the function fails, the return value is **FALSE**, and no frames are allocated. To get extended error information, call <a href="https://msdn.microsoft.com/library/windows/desktop/ms679360(v=vs.85).aspx">GetLastError</a>.


## Remarks  

This API allocates physical memory pages to be mapped within a region of a specified process.  

**XMemAllocatePhysicalPages** is useful for those times when it may be desirable for applications to pre-allocate many runs of physically contiguous pages and subdivide them into separate 64KB pages based on changing conditions determined dynamically at runtime. **XMemAllocatePhysicalPages** offers allocation of physical pages without placing them into the virtual address space.  

**XMemAllocatePhysicalPages** allocates the requested amount of memory in physical pages. Regardless of the use of **XMEM_2MB_CLUSTERS**, the page numbers in the returned array refer to individual 64KB pages.  These pages may freely be used when mapping into reservations made using **MEM_64K_PAGES**.  However, contiguous, 2MB clusters, as are returned when **XMEM_2MB_CLUSTERS** is specified are required when mapping into reservations made with **MEM_2MB_PAGES**. Only the first physical page of each 2MB cluster is used when mapping into reservations made with **MEM_2MB_PAGES**.

On return, *NumberOfPages* may return less than the number of pages requested.  

To free pages allocated with **XMemAllocatePhysicalPages**, call [XMemFreePhysicalPages](./xmemfree.md).  

Example:
```cpp
ULONG_PTR PageArray[64];
ULONG_PTR PageCount = RTL_NUMBER_OF(PageArray);
XMemAllocatePhysicalPages(XMEM_2MB_CLUSTERS, &PageCount, PageArray);

// Allocate 4MB of reserved space as both 64KB page sizes and 2MB page sizes
PVOID RWAddress = XMemVirtualAlloc(NULL,
    4 * 1024 * 1024,
    MEM_64K_PAGES | MEM_RESERVE,
    XMEM_CPU | XMEM_MAPPABLE,
    PAGE_READWRITE);

PVOID ROAddress = XMemVirtualAlloc(NULL,
    4 * 1024 * 1024,
    MEM_2MB_PAGES | MEM_RESERVE,
    XMEM_CPU | XMEM_MAPPABLE,
    PAGE_READONLY);

// Map the physical pages into the 64k address reservation
XMemMapPhysicalPages(RWAddress, PageCount, PageArray);

// Map the physical pages into the 2MB address reservation
// Use only the first physical page of each 2MB run
ULONG_PTR PageArray2MB[2];
PageArray2MB[0] = PageArray[0];
PageArray2MB[1] = PageArray[32];
XMemMapPhysicalPages(ROAddress, 2, PageArray2MB);

memset(RWAddress, 0x17, 4 * 1024 * 1024);
assert (memcmp(RWAddress, ROAddress, 4 * 1024 * 1024)==0);

// Unmap the regions, the address reservation is preserved
XMemMapPhysicalPages(ROAddress, 2, NULL);
XMemMapPhysicalPages(RWAddress, 64, NULL);

// Release the physical pages back to the MM
XMemFreePhysicalPages(PageCount, PageArray);

// Release the two reserved address regions
VirtualFree(RWAddress, 0, MEM_RELEASE);
VirtualFree(ROAddress, 0, MEM_RELEASE);
```

## Requirements  

**Header:** xmem.h  

**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## See also  

[XMem reference](../reference\system\xmem/xmem_members.md)  
[XMemVirtualAlloc](./xmemvirtualalloc.md)  
[XMemMapPhysicalPages](./xmemmapphysicalpagesscatter.md)  
[XMemFreePhysicalPages](./xmemfree.md)  


