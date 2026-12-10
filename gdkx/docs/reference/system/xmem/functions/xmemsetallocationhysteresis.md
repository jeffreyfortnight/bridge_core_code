---
author: M-Stahl
title: "XMemSetAllocationHysteresis"
description: "Sets the hysteresis amount for a given heap, rounded up to an internal allocation boundary (4 MB)."
kindex: XMemSetAllocationHysteresis
ms.author: dannych
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemSetAllocationHysteresis  

Sets the hysteresis amount for a given heap, rounded up to an internal allocation boundary (4 MB).  

## Syntax  
  
```cpp
BOOL XMemSetAllocationHysteresis(  
         DWORD MemType,  
         BOOL LargeHeap,  
         SIZE_T Size  
)  
```  
  
### Parameters  
  
*MemType* &nbsp;&nbsp;\_In\_  
Type: DWORD  

Refers to the **XALLOC_MEMTYPE_GRAPHICS** constant describing the heap. See the [XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md) topic for details on these constants.  


*LargeHeap* &nbsp;&nbsp;\_In\_  
Type: BOOL  

  
True if the heap is "large"; where "large" heaps are used to satisfy allocations that are 4 KB to 128 KB, or whose alignment is specified as 4 KB or higher; and "small" heaps are used to satisfy allocations that are smaller than 4 KB and whose alignment is specified as less than 4 KB.  


*Size* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  

  
The amount of hysteresis (that is, the minimum amount of free memory that will be retained by the heap before additional free memory is returned to the operating system), in bytes. The heap implementation may round up the specified hysteresis amount to an internal allocation boundary (currently 4 MB).  


  
### Return value
Type: BOOL
  
Returns TRUE if the hysteresis could be set, else FALSE.   
  
  
## Remarks

Hysteresis can be set on each of the separate heaps that **XMemAllocDefault** maintains. There are separate heaps for every memory type enumerated by the XALLOC_MEMTYPE_GRAPHICS constants. **NOTE:** Only the graphics types maintain heaps.  

To get the hysteresis amount for a given heap, use [XMemGetAllocationHysteresis](./xmemgetallocationhysteresis.md).  

## Requirements  
  
**Header:** xmem.h
  
**Library:** xmem.lib
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[XMem reference](../reference\system\xmem/xmem_members.md)  
[XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md)  
[XMemGetAllocationHysteresis](./xmemgetallocationhysteresis.md)  
  
  


