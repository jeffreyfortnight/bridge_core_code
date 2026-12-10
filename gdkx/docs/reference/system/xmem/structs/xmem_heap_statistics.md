---
author: M-Stahl
title: "XMEM_HEAP_STATISTICS"
description: "Contains statistics for a given heap."
kindex: XMEM_HEAP_STATISTICS
ms.author: dannych
ms.topic: reference
edited: 05/15/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMEM_HEAP_STATISTICS
  
Contains statistics for a given heap.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XMEM_HEAP_STATISTICS {  
    ULONG dwSize;  
    ULONG dwPageGroupSize;
    SIZE_T dwMaximumAllocatedSize;  
    SIZE_T dwMinimumFreeDepth;  
    ULONG dwAllocationCount;  
    ULONG dwFreeCount;  
} XMEM_HEAP_STATISTICS  
```
  
<a id="membersSection"></a>
  
### Members
  
*dwSize*  
Type: ULONG  
  
The size of the `XMEM_HEAP_STATISTICS` structure. This member must be set before passing the structure to [XMemGetAllocationStatistics](../functions/xmemgetallocationstatistics.md).  

*dwPageGroupSize*  
Type: ULONG  
  
TBD  
  
*dwMaximumAllocatedSize*  
Type: SIZE_T  
  
The maximum size to which the heap has ever grown, in bytes.  
  
*dwMinimumFreeDepth*  
Type: SIZE_T  
  
The amount of free memory that was never put to use, in bytes. It is reset after every call to change the hysteresis amount or to preallocate pages. If this number is non-zero, it means that hysteresis is set too high because there are allocated pages that were never used.  
  
*dwAllocationCount*  
Type: ULONG  
  
The number of times this heap has called the kernel asking for memory.  
  
*dwFreeCount*  
Type: ULONG  
  
The number of times this heap has called the kernel to return memory.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure is used by [XMemGetAllocationStatistics](../functions/xmemgetallocationstatistics.md) to provide statistics about a given heap. For more information about graphics memory, see [Graphics memory overview for the GDK](../features\graphics/graphics-memory-overview.md).  
  
The following example illustrates how to use the `XMemGetAllocationStatistics` function to populate this structure with statistics for "garlic" (CPU write-combined and GPU noncoherent) memory.  
  
```cpp
XMEM_HEAP_STATISTICS statistics;
statistics.dwSize = sizeof( statistics );
BOOL success = XMemGetAllocationStatistics(XALLOC_MEMTYPE_GRAPHICS_WRITECOMBINE, TRUE, &statistics);
```  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Diagnostics and memory tracking](../features\console\memory/system-memory-diagnostics.md)  
[XALLOC_ATTRIBUTES](./xalloc_attributes.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


