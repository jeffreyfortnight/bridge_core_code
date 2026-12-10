---
author: M-Stahl
title: "XMemSetAllocationHooks"
description: "Used by titles to register memory allocation hooks."
kindex: XMemSetAllocationHooks
ms.author: dannych
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemSetAllocationHooks  

This API has been deprecated. Please refer to [XMEM_ALLOCATION_HOOKS](../structs/xmem_allocation_hooks.md) instead.

Used by titles to register memory allocation hooks.  

## Syntax  
  
```cpp
VOID XMemSetAllocationHooks(  
         PXMEMALLOC_ROUTINE AllocRoutine,  
         PXMEMFREE_ROUTINE FreeRoutine  
)  
```  
  
### Parameters  
  
*AllocRoutine* &nbsp;&nbsp;\_In\_  
Type: PXMEMALLOC_ROUTINE  

  
Pointer to the title's allocation function. See the [XMEMALLOC_ROUTINE](./xmemalloc.md) topic for the definition of this function.  


*FreeRoutine* &nbsp;&nbsp;\_In\_  
Type: PXMEMFREE_ROUTINE  

  
Pointer to the title's deallocation function. See the [XMEMFREE_ROUTINE](./xmemfree.md) topic for the definition of this function.  


  
### Return value
Type: VOID
  
  
## Remarks  
  
Allocations can be monitored (or overridden) with a title provided callback through the **XMemSetAllocationHooks** function. With proper use of this API, titles can track nearly every allocation made from the title code as well as the majority of the platform code.  
  
If titles choose not to provide their own allocation hooks, **XMemAllocDefault** and **XMemFreeDefault** will be used instead (see xmem.h for the declaration of these hooks.) If titles desire to provide allocation hooks for the sake of tracking, but do not wish to implement their own allocator, they can call into the default allocator directly.
  
It is important to provide an implementation for both [XMEMALLOC_ROUTINE](./xmemalloc.md) and [XMEMFREE_ROUTINE](./xmemfree.md) if you hook them; hooking only one of them will be considered an error.
  

## Requirements  
  
**Header:** xmem.h
  
**Library:** xmem.lib
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[XMem reference](../reference\system\xmem/xmem_members.md)  
[XMEMALLOC_ROUTINE](./xmemalloc.md)  
[XMEMFREE_ROUTINE](./xmemfree.md)  
  
  


