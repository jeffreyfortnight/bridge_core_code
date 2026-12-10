---
author: M-Stahl
title: "XMemPreallocateFreeSpace"
description: "Allocates free pages for a heap up to its hysteresis value."
kindex: XMemPreallocateFreeSpace
ms.author: dannych
ms.topic: reference
edited: 06/04/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemPreallocateFreeSpace
  
Allocates free pages for a heap up to its hysteresis value.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
BOOL XMemPreallocateFreeSpace(  
         DWORD MemType,  
         BOOL LargeHeap  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*MemType* &nbsp;&nbsp;\_In\_  
Type: DWORD  
  
The **XALLOC_MEMTYPE_GRAPHICS** constant that describes the heap. For more information, see [XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md).  
  
*LargeHeap* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Indicates whether the heap is "large". If set to true, the heap is considered "large"; otherwise, the heap is considered "small". "Large" heaps are used to satisfy allocations that are 4 KB to 128 KB, or whose alignment is specified as 4 KB or higher; and "small" heaps are used to satisfy allocations that are smaller than 4 KB and whose alignment is specified as less than 4 KB.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: BOOL  
  
Returns `TRUE` if all pages could be allocated; otherwise, `FALSE`.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function allocates free space for the heap described in *MemType*, up to the hysteresis amount for that heap. Use [XMemGetAllocationHysteresis](./xmemgetallocationhysteresis.md) to get the hysteresis amount for a heap, or [XMemSetAllocationHysteresis](./xmemsetallocationhysteresis.md) to specify the hysteresis amount for a heap. For more information, see [Memory](../features\console\memory/system-memory-overview.md).
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


