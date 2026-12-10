---
author: M-Stahl
title: "XMemGetAllocationStatistics"
description: "Gets the statistics for a given heap."
kindex: XMemGetAllocationStatistics
ms.author: dannych
ms.topic: reference
edited: 05/15/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemGetAllocationStatistics
  
Gets the statistics for a given heap.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
BOOL XMemGetAllocationStatistics(  
         DWORD MemType,  
         BOOL LargeHeap,  
         PXMEM_HEAP_STATISTICS Statistics  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*MemType* &nbsp;&nbsp;\_In\_  
Type: DWORD  
  
The `XALLOC_MEMTYPE_GRAPHICS_*` constant describing the heap. For more information, see the [MemoryType](xalloc_attributes.md#memorytypeSection) section in [XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md).  
  
*LargeHeap* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
`TRUE` if the heap is "large"; otherwise, `FALSE`. A "large" heap is used to satisfy allocations that are 4 KB to 128 KB, or whose alignment is specified as 4 KB or higher. By comparison, a "small" heap is used to satisfy allocations that are smaller than 4 KB and whose alignment is specified as less than 4 KB.  
  
*Statistics* &nbsp;&nbsp;\_Inout\_  
Type: PXMEM_HEAP_STATISTICS  
  
A pointer to the [XMEM_HEAP_STATISTICS](../structs/xmem_heap_statistics.md) structure to contain the statistics.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: BOOL  
  
Returns `TRUE` if the [XMEM_HEAP_STATISTICS](../structs/xmem_heap_statistics.md) structure could be populated; otherwise, `FALSE`.  
  
<a id="remarksSection"></a>
  
## Remarks  
  
This function returns statistics, such as the maximum allocated size and allocation count, in an `XMEM_HEAP_STATISTICS` structure for the heap described in `MemType`. For more information about graphics memory, see [Graphics memory overview for the GDK](../features\graphics/graphics-memory-overview.md).  
  
The following example illustrates how to use this function to get statistics for "garlic" (CPU write-combined and GPU noncoherent) memory.  
  
```cpp
XMEM_HEAP_STATISTICS statistics;
statistics.dwSize = sizeof( statistics );
BOOL success = XMemGetAllocationStatistics(XALLOC_MEMTYPE_GRAPHICS_WRITECOMBINE, TRUE, &statistics);  
```  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Diagnostics and memory tracking](../features\console\memory/system-memory-diagnostics.md)  
[XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md)  
[XMEM_HEAP_STATISTICS](../structs/xmem_heap_statistics.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


