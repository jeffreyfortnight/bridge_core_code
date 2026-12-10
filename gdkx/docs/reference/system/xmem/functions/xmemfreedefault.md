---
author: M-Stahl
title: "XMemFreeDefault"
description: "The default memory deallocate routine."
kindex: XMemFreeDefault
ms.author: afarrier
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemFreeDefault  

The default memory deallocation routine.

## Syntax  

```cpp
VOID XMemFreeDefault(
                PVOID Address,
                ULONGLONG Attributes
)
```

### Parameters

*Address*  &nbsp;&nbsp;Type: PVOID 

\[in\] The address of the block to deallocate, must have been previously allocated using XMemAllocDefault.

*Attributes*  
Type: ULONGLONG 

\[in\] Attributes of the allocation. Refer to [XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md)

**Remarks**

Two default functions are exported by the system: [*XMemAllocDefault*](./xmemalloc.md)
and *XmemFreeDefault*.
These represent the initial values of the allocation hooks. If titles choose not to provide their own allocation hooks, these system default allocators will be used instead. If titles desire to provide allocation hooks for the sake of tracking, but do not wish to implement their own allocator, they can call into the default allocator directly.

**See also**

[*xmem_set_allocation_hooks*](../macros/xmem_set_allocation_hooks.md)

[*xmem_allocation_hooks*](../structs/xmem_allocation_hooks.md)

