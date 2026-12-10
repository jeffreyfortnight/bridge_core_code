---
author: M-Stahl
title: "XMEM_ALLOCATION_HOOKS"
description: "Represents the hooks to memory allocation and de-allocation functions for a title."
kindex: XMEM_ALLOCATION_HOOKS
ms.author: dannych
ms.topic: reference
edited: 05/15/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMEM_ALLOCATION_HOOKS
  
Represents the hooks to memory allocation and de-allocation functions for a title.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XMEM_ALLOCATION_HOOKS {  
    PXMEMALLOC_ROUTINE AllocRoutine;  
    PXMEMFREE_ROUTINE FreeRoutine;  
} XMEM_ALLOCATION_HOOKS  
```
  
<a id="membersSection"></a>
  
### Members
  
*AllocRoutine*  
Type: PXMEMALLOC_ROUTINE  
  
A pointer to the title's allocation function. For more information about implementing an application-defined memory allocation function, see [XMEMALLOC_ROUTINE](../functions/xmemalloc_routine.md) and [XMemAlloc](../functions/xmemalloc.md).  
  
*FreeRoutine*  
Type: PXMEMFREE_ROUTINE  
  
A pointer to the title's de-allocation function. For more information about implementing an application-defined memory de-allocation function, see [XMEMFREE_ROUTINE](../functions/xmemfree_routine.md) and [XMemFree](../functions/xmemfree.md).  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure is used by the [XMEM_SET_ALLOCATION_HOOKS](../macros/xmem_set_allocation_hooks.md) macro to register application-defined memory allocation and de-allocation functions for your title. For more information about graphics memory, see [Graphics memory overview for the GDK](../features\graphics/graphics-memory-overview.md).  
  
> [!NOTE]
> The [XMemSetAllocationHooks](../functions/xmemsetallocationhooks.md) function is deprecated. Use this macro instead of the `XMemSetAllocationHooks` function to register your title's memory allocation and de-allocation functions.  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XMEM_SET_ALLOCATION_HOOKS](../macros/xmem_set_allocation_hooks.md)  
[XMEMALLOC_ROUTINE](../functions/xmemalloc_routine.md)  
[XMEMFREE_ROUTINE](../functions/xmemfree_routine.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


