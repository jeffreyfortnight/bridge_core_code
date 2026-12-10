---
author: M-Stahl
title: "XMEM_BASIC_INFORMATION"
description: "Contains information about a range of pages in the virtual address space of a process."
kindex: XMEM_BASIC_INFORMATION
ms.author: dannych
ms.topic: reference
edited: 06/04/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMEM_BASIC_INFORMATION
  
Contains information about a range of pages in the virtual address space of a process.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XMEM_BASIC_INFORMATION {  
    PVOID BaseAddress;  
    PVOID AllocationBase;  
    DWORD AllocationProtect;  
    SIZE_T RegionSize;  
    DWORD State;  
    DWORD Protect;  
    DWORD Type;  
    ULONGLONG XMemFlags;  
    DWORD TagCode;  
    CHAR TagFourCC[4];  
} XMEM_BASIC_INFORMATION  
```
  
<a id="membersSection"></a>
  
### Members
  
*BaseAddress*  
Type: PVOID  
  
A pointer to the base address of the region of pages.  
  
*AllocationBase*  
Type: PVOID  
  
A pointer to the base address of a range of pages allocated by the [XMemVirtualAlloc](../functions/xmemvirtualalloc.md) function. The page pointed to by the *BaseAddress* member is contained within this allocation range.  
  
*AllocationProtect*  
Type: DWORD  
  
The memory protection option when the region was initially allocated. This member can be one of the [memory protection constants](/windows/desktop/Memory/memory-protection-constants), or 0 if the caller does not have access.  
  
*RegionSize*  
Type: SIZE_T  
  
The size of the region beginning at the base address in which all pages have identical attributes, in bytes.  
  
*State*  
Type: DWORD  
  
The state of the pages in the region. This member can be one of MEM_COMMIT, MEM_FREE, or MEM_RESERVE as well as the page size.  
  
| State | Value | Meaning |  
| :--- | :--- | :--- |  
| `MEM_COMMIT` | 0x1000 | Indicates committed pages for which physical storage has been allocated, either in memory or in the paging file on disk. |  
| `MEM_FREE` | 0x10000 | Indicates free pages not accessible to the calling process and available to be allocated. For free pages, the information in the *AllocationBase*, *AllocationProtect*, *Protect*, and *Type* members is undefined. |  
| `MEM_RESERVE` | 0x2000 | Indicates reserved pages where a range of the process's virtual address space is reserved without any physical storage being allocated. For reserved pages, the information in the *Protect* member is undefined. |  
| `MEM_WRITE_WATCH` | 0x200000 | Indicates the range participates in write watching. |  
| `MEM_64K_PAGES` | 0x20400000 | Indicates the range uses 64KB page sizes. |  
| `MEM_2MB_PAGES` | 0x20000000 | Indicates the range uses 2MB page sizes. |  
  
*Protect*  
Type: DWORD  
  
The access protection of the pages in the region. This member is one of the values listed for the *AllocationProtect* member.  
  
*Type*  
Type: DWORD  
  
The type of pages in the region. The following types are defined.  
  
| Type | Value | Meaning |  
| :--- | :--- | :--- |  
| `MEM_IMAGE` | 0x1000000 | Indicates that the memory pages within the region are mapped into the view of an image section. |  
| `MEM_MAPPED` | 0x40000 | Indicates that the memory pages within the region are mapped into the view of a section. |  
| `MEM_PRIVATE` | 0x20000 | Indicates that the memory pages within the region are private (that is, not shared by other processes). |  
  
*XMemFlags*  
Type: ULONGLONG  
  
The *XMemFlags* value is set to the value provided to [XMemVirtualAlloc](../functions/xmemvirtualalloc.md) when the memory was allocated. If the memory is allocated with [VirtualAlloc](/windows/desktop/api/memoryapi/nf-memoryapi-virtualalloc), the `XMEM_CPU` value is specified. For more information, see [Remarks](#remarksSection).  
  
*TagCode*  
Type: DWORD  
  
An encoded 24-bit representation of the *TagFourCC* member.  
  
*TagFourCC*  
Type: CHAR[4]  
  
An optional four character code associated with a committed region of memory allocated with [XMemVirtualAlloc](../functions/xmemvirtualalloc.md).  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure is used by [XMemVirtualQuery](../functions/xmemvirtualquery.md) to retrieve information about a range of pages in the virtual address space of the calling process. For more information about memory allocation, see [Working with the Microsoft GDK Game OS memory manager](../features\console\memory/system-memory-working.md).  
  
Memory owned by the title will always have a value for *XMemFlags*. At a minimum, *XMemFlags* is set to `XMEM_CPU` for memory owned by the title. If *XMemFlags* is set to 0, then the memory is owned by the system and is not counted against the game's limit.  

Write watching (indicated by the `MEM_WRITE_WATCH` flag) is automatically enabled for all `XMEM_GRAPHICS` allocations when PIX GPU captures are possible.  PIX utilizes write watching to accurately capture memory changes for GPU captures.  It is also applied if `MEM_WRITE_WATCH` is specified in calls to [XMemVirtualAlloc](../functions/xmemvirtualalloc.md) or [VirtualAlloc](/windows/desktop/api/memoryapi/nf-memoryapi-virtualalloc).

<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XMemVirtualAlloc](../functions/xmemvirtualalloc.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  

